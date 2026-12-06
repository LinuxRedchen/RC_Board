# 工程源文件

`ESP32RC-Car-V1.0.epro2` —— 立创EDA 专业版工程包，已入库。

| 项 | 值 |
| --- | --- |
| 文件 | `ESP32RC-Car-V1.0.epro2` |
| 大小 | 1,839,840 B（1.8 MiB） |
| SHA-256 | `8c1be36e993b8277d9e6b8ba64f0eb1f11a89c605ecbd82b39c66a087f195ebe` |
| 来源 | 作者导出的 `ProPrj_天工芯锐ESP32RC一代Car系列—驱控一体_2026-12-06.epro2`，逐字节一致 |
| 状态 | ✅ **未加密**，拿到就能直接打开、改、重新导出 |

校验自己手上的副本：

```bash
sha256sum ESP32RC-Car-V1.0.epro2
# 或 Windows PowerShell
Get-FileHash ESP32RC-Car-V1.0.epro2 -Algorithm SHA256
```

## 包内结构

外层是普通 ZIP，不含加密条目（`compress_type` 全部是 0 或 8）：

| 未压缩大小 | 条目 | 说明 |
| --- | --- | --- |
| ~2 KB | `project2.json` | 工程元信息、面板/图纸索引 |
| 数 MB | `IMAGE/*.webp` | PCB / 原理图预览图，README 里的 `pcb-preview.png` 就是它转出来的 |
| ~8 MB | `*.epru` | 真正的工程数据：原理图、PCB、封装、网络表 |

`.epru` **不是 ZIP**，而是一串拼接的 JSON：`{"type":"DOCHEAD","ticket":N}` 起头，之后按
`{"docType":"...","uuid":"..."}` 分文档，每个文档内再按 `{"type":"X","ticket":N,"id":[...]}` + 负载 成对排列。

本仓库的 `bom/*.csv` 和 `docs/pinout.md` 就是直接解析这个文件得出的——用的是 `PAD_NET`、`ATTR`、`STRING` 三类对象，没有靠人工抄图。

## 打开方式

立创EDA 专业版 → `文件 → 打开 → 立创EDA 专业版工程`，选中本文件，**无需密码**。

打开后可做：

- 看原理图 4 页（主控 / 电源 / 驱动 / 引脚）
- 改 PCB 并重新导出 Gerber
- `设计 → 检查 DRC`，`工具 → 物料清单` 导出最新 BOM
- `文件 → 导出 → 立创EDA 源文件` 得到新版本

## 从工程里重新导出产物

`hardware/` 下还缺原理图 PDF、STEP 和坐标文件（Gerber 已入库），都从这个包导出即可：

| 产物 | 菜单路径 | 目标位置 |
| --- | --- | --- |
| Gerber + 钻孔 | `制造 → 一键 PCB 制造文件` | `hardware/pcb/ESP32RC-Car-V1.0-Gerber.zip` |
| 坐标（贴片） | `制造 → 坐标文件`，格式选 CSV | `hardware/pcb/pick-place-V1.0.csv` |
| 原理图 PDF | 原理图页 `文件 → 导出 → PDF` | `hardware/schematic/schematic-V1.0.pdf` |
| STEP | PCB 页 `文件 → 导出 → 3D 模型` | `hardware/3d/ESP32RC-Car-V1.0.step` |
| BOM | `工具 → 物料清单 → 导出` | 覆盖 `hardware/bom/BOM-ESP32RC-Car-V1.0.csv` |

导出后跑一遍 [`tools/release.sh`](../../../../tools/release.sh) 就能打 Release 包。
