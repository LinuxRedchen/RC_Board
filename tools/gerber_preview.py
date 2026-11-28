#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""从 Gerber 生成 PCB 叠层预览图。

只实现了本工程用到的 RS-274X 子集：
  · 标准光圈 C（圆）/ R（矩形）/ O（长圆）
  · G01 直线、G02/G03 圆弧（折线近似）
  · G36/G37 区域填充
  · 暗极性（LPD）绘制；LPC 忽略

用法：
    python tools/gerber_preview.py hardware/pcb/gerber -o preview.png
    python tools/gerber_preview.py hardware/pcb/gerber -s 30 -o big.png

依赖：Pillow
"""

import argparse
import math
import os
import re

from PIL import Image, ImageDraw

# 层 -> 颜色（R, G, B, A），按绘制顺序从底到顶
LAYERS = [
    ('Gerber_TopLayer.GTL',           (196,  62,  52, 240), 'top copper'),
    ('Gerber_BottomLayer.GBL',        ( 56, 140, 196, 150), 'bottom copper'),
    ('Gerber_TopSilkscreenLayer.GTO', (238, 238, 238, 255), 'silkscreen'),
    ('Gerber_BoardOutlineLayer.GKO',  (248, 200,  70, 255), 'outline'),
]

DEFAULT_BG = (13, 17, 23, 255)


def parse_apertures(text):
    """%ADD10C,0.2032*% -> {10: ('C', [0.2032])}"""
    out = {}
    for m in re.finditer(r'%ADD(\d+)([CRO]),([0-9.X]+)\*%', text):
        out[int(m.group(1))] = (m.group(2), [float(v) for v in m.group(3).split('X')])
    return out


def flatten_arc(x0, y0, x1, y1, i, j, clockwise, steps_per_quad=24):
    """把 G02/G03 圆弧折线化，返回起点之后的点列。"""
    cx, cy = x0 + i, y0 + j
    r = math.hypot(x0 - cx, y0 - cy)
    a0 = math.atan2(y0 - cy, x0 - cx)
    a1 = math.atan2(y1 - cy, x1 - cx)
    if clockwise:
        while a1 >= a0:
            a1 -= 2 * math.pi
    else:
        while a1 <= a0:
            a1 += 2 * math.pi
    n = max(4, int(abs(a1 - a0) / (math.pi / 2) * steps_per_quad))
    pts = [(cx + r * math.cos(a0 + (a1 - a0) * t / n),
            cy + r * math.sin(a0 + (a1 - a0) * t / n)) for t in range(1, n + 1)]
    pts[-1] = (x1, y1)
    return pts


def parse_gerber(path):
    """解析单层，返回 (strokes, flashes, regions, apertures)，坐标单位 mm。"""
    text = open(path, encoding='utf-8', errors='replace').read()
    aps = parse_apertures(text)
    strokes, flashes, regions = [], [], []

    body = re.sub(r'%[^%]*%', '', text)   # 去掉 %...% 指令块

    cur_ap = None
    x = y = 0.0
    mode = 1                # 1 = 直线, 2 = 顺时针弧, 3 = 逆时针弧
    in_region = False
    poly = []
    last_d = None

    for raw in body.splitlines():
        line = raw.strip()
        if not line or line.startswith('G04'):
            continue
        for block in (b.strip() for b in line.split('*')):
            if not block:
                continue

            msel = re.fullmatch(r'(?:G54)?D(\d+)', block)
            if msel and int(msel.group(1)) >= 10:
                cur_ap = int(msel.group(1))
                continue
            if block == 'G36':
                in_region, poly = True, []
                continue
            if block == 'G37':
                if len(poly) >= 3:
                    regions.append(poly)
                in_region, poly = False, []
                continue
            if block in ('G74', 'G75', 'M00', 'M02'):
                continue
            if re.fullmatch(r'G0[123]', block):
                mode = int(block[1:])
                continue

            mx = re.search(r'X(-?\d+)', block)
            my = re.search(r'Y(-?\d+)', block)
            mi = re.search(r'I(-?\d+)', block)
            mj = re.search(r'J(-?\d+)', block)
            md = re.search(r'D0([123])', block)
            if not (mx or my or md):
                continue

            # 坐标格式由 %FSLAX45Y45% 声明：4 位整数 + 5 位小数，单位 mm
            nx = int(mx.group(1)) / 1e5 if mx else x
            ny = int(my.group(1)) / 1e5 if my else y
            i = int(mi.group(1)) / 1e5 if mi else 0.0
            j = int(mj.group(1)) / 1e5 if mj else 0.0
            d = int(md.group(1)) if md else last_d

            if d == 2:                              # 移动
                x, y = nx, ny
                if in_region:
                    poly = [(x, y)]
            elif d == 1:                            # 画线 / 描边
                pts = [(x, y)]
                if mode in (2, 3):
                    pts += flatten_arc(x, y, nx, ny, i, j, clockwise=(mode == 2))
                else:
                    pts.append((nx, ny))
                if in_region:
                    poly.extend(pts[1:])
                else:
                    strokes.extend((cur_ap, a, b) for a, b in zip(pts, pts[1:]))
                x, y = nx, ny
            elif d == 3:                            # 闪光（贴焊盘）
                flashes.append((cur_ap, (nx, ny)))
                x, y = nx, ny
            last_d = d

    return strokes, flashes, regions, aps


def layer_bbox(paths, pad=1.0):
    xs, ys = [], []
    for path in paths:
        if not os.path.exists(path):
            continue
        strokes, flashes, regions, _ = parse_gerber(path)
        for _, a, b in strokes:
            xs += [a[0], b[0]]
            ys += [a[1], b[1]]
        for _, p in flashes:
            xs.append(p[0])
            ys.append(p[1])
        for poly in regions:
            xs += [p[0] for p in poly]
            ys += [p[1] for p in poly]
    return (min(xs) - pad, min(ys) - pad, max(xs) + pad, max(ys) + pad)


def draw_layer(path, color, box, scale):
    strokes, flashes, regions, aps = parse_gerber(path)
    x0, y0, x1, y1 = box
    img = Image.new('RGBA', (int((x1 - x0) * scale), int((y1 - y0) * scale)), (0, 0, 0, 0))
    dr = ImageDraw.Draw(img)

    def to_px(p):
        return ((p[0] - x0) * scale, (y1 - p[1]) * scale)   # Gerber 的 Y 轴朝上，像素朝下

    for poly in regions:
        pts = [to_px(p) for p in poly]
        if len(pts) >= 3:
            dr.polygon(pts, fill=color)

    for ap, a, b in strokes:
        shape, prm = aps.get(ap, ('C', [0.15]))
        w = prm[0] if shape == 'C' else min(prm[:2])
        w = max(1, int(round(w * scale)))
        pa, pb = to_px(a), to_px(b)
        dr.line([pa, pb], fill=color, width=w)
        r = w / 2.0
        for q in (pa, pb):                                  # 圆头，避免折线拐角出现缺口
            dr.ellipse([q[0] - r, q[1] - r, q[0] + r, q[1] + r], fill=color)

    for ap, p in flashes:
        shape, prm = aps.get(ap, ('C', [0.15]))
        cx, cy = to_px(p)
        if shape == 'C':
            r = prm[0] / 2 * scale
            dr.ellipse([cx - r, cy - r, cx + r, cy + r], fill=color)
        else:
            w, h = prm[0] * scale, prm[1] * scale
            if shape == 'O':
                dr.rounded_rectangle([cx - w / 2, cy - h / 2, cx + w / 2, cy + h / 2],
                                     radius=min(w, h) / 2, fill=color)
            else:
                dr.rectangle([cx - w / 2, cy - h / 2, cx + w / 2, cy + h / 2], fill=color)
    return img


def main():
    ap = argparse.ArgumentParser(description='Gerber -> PNG 叠层预览')
    ap.add_argument('folder', help='Gerber 文件所在目录')
    ap.add_argument('-o', '--out', default='pcb-preview.png')
    ap.add_argument('-s', '--scale', type=float, default=20.0, help='像素/毫米，默认 20')
    args = ap.parse_args()

    present = [(os.path.join(args.folder, f), c) for f, c, _ in LAYERS
               if os.path.exists(os.path.join(args.folder, f))]
    if not present:
        raise SystemExit('目录里没找到预期的 Gerber 文件：%s' % args.folder)

    # 优先用板框定窗；丝印会画出板外（排针、连接器本体），不能用全图包围盒
    outline = os.path.join(args.folder, LAYERS[-1][0])
    box = layer_bbox([outline] if os.path.exists(outline) else [p for p, _ in present])
    print('板框 %.2f × %.2f mm' % (box[2] - box[0] - 2, box[3] - box[1] - 2))

    canvas = Image.new('RGBA',
                       (int((box[2] - box[0]) * args.scale), int((box[3] - box[1]) * args.scale)),
                       DEFAULT_BG)
    for path, color in present:
        canvas = Image.alpha_composite(canvas, draw_layer(path, color, box, args.scale))
    canvas.convert('RGB').save(args.out)
    print('已保存', args.out, canvas.size)


if __name__ == '__main__':
    main()
