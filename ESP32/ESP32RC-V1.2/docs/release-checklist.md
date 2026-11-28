[← 板卡说明](../README.md) · [ESP32RC-V1.2](../)

# 本板开源发布检查清单

照着走一遍，这块板就是「能给别人看、别人能复刻」的状态。仓库级结构见 [`../../../docs/repo-structure.md`](../../../docs/repo-structure.md)。

---

## A. 从立创EDA 导出硬件文件

在 **立创EDA 专业版** 打开工程，逐项导出并放到对应目录：

| # | 操作路径 | 目标文件 | 放到 | 状态 |
| --- | --- | --- | --- | --- |
| 1 | `文件 → 导出 → 立创EDA 源文件`（**取消勾选「加密」/ 设置密码**） | `ESP32RC-V1.2.epro2` | `hardware/source/` | ⚠️ 已入库（加密，见 [`../hardware/source/README.md`](../hardware/source/README.md)） |
| 2 | `文件 → 导出 → 原理图 PDF`（彩色、含位号与网络名） | `schematic-V1.2.pdf` | `hardware/schematic/` | ✅ 已入库 |
| 3 | `文件 → 导出 → Gerber`（勾选全部层 + 钻孔，打包 ZIP） | `ESP32RC-V1.2-Gerber.zip` | `hardware/pcb/` | ✅ 已入库 |
| 4 | `文件 → 导出 → 坐标文件（Pick and Place）` | `pick-place-V1.2.csv` | `hardware/pcb/` | ❌ 待补 |
| 5 | `文件 → 导出 → BOM`（含位号、规格、封装、数量；**去掉单价与供应商链接**） | `bom-V1.2.csv` | `hardware/bom/` | ❌ 待补 |
| 6 | `文件 → 导出 → 3D 模型（STEP）` | `ESP32RC-V1.2.step` | `hardware/3d/` | ❌ 待补 |
| 7 | 另存 3D 预览截图（关掉右侧属性栏，尽量干净） | `board-3d.png` | `docs/images/` | ⚠️ 现为 EDA 截图 |

> ⚠️ **第 1 步仍是唯一没闭合的**：入库的 `.epro2` 是 **AES 加密**的（`project2.json`、`IMAGE/*.webp`、内层 `*.epru` 全部加密），别人下载后打不开，改不了设计。重导一份不加密的覆盖同名文件即可，步骤与验证方式见 [`../hardware/source/README.md`](../hardware/source/README.md)。

### 导出后的自检

- [x] 解压 Gerber ZIP，层数与层名正确 —— 17 文件、4 层（GTL / G1 / G2 / GBL）+ 钻孔 + 飞针，已逐层解析验证，板框实测 99.0 × 65.0 mm
- [ ] 打开 `schematic-V1.2.pdf`，确认位号、网络名清晰可读（放大 200% 仍清晰）
- [ ] BOM 里没有内部采购价、库存、私人备注
- [ ] STEP 文件能正常打开，板框尺寸与 PCB 一致

---

## B. 替换占位内容

已完成（原理图核对后）：

- [x] `docs/pinout.md` 按原理图逐脚核对（仅剩 3 处已在文中标记）
- [x] `docs/hardware.md` 电源架构、接口、按键、指示灯全部对齐原理图
- [x] `firmware/.../board_pins.h` 填入真实 GPIO（`STEER/RELAY` 待实测）
- [x] `CHANGELOG.md` 补上 V1.2 实际改动与已知问题
- [x] `hardware/schematic/schematic-V1.2.pdf` 入库
- [x] `hardware/pcb/` Gerber 入库 + 尺寸/孔径实测数据（99 × 65 mm、Ø0.305 过孔、0.20 mm 线宽）

仍需你确认：

- [x] 根目录 `LICENSE` 中 `Source location` 已填入仓库地址
- [ ] 根目录 [`LICENSE`](../../../LICENSE) 用 CERN 官方全文覆盖（当前为许可声明 + 中文摘要，见文件内说明）
- [ ] `STEERIO / RELAYIO` 用万用表/示波器实测，确定是 `IO1/IO2` 还是 `IO17/IO21`
- [ ] `H3` 屏口 8 个信号名实测（尤其 `IO7` 是否为 BLK）
- [ ] 板卡重量补进 `docs/hardware.md`（尺寸与孔位已从 Gerber 取得，无需再量）
- [ ] 替换 `docs/images/board-3d.png` 为干净渲染图（现为 EDA 截图）
- [ ] 按 `hardware/pcb/README.md` 的参数表核对板厚 / 铜厚 / 表面处理是否与实物一致

---

## C. 发布前「红队」自查

- [ ] 工程文件里是否残留**个人路径、学校名、队友手机号**等信息
- [ ] 截图里是否有**未公开的聊天窗口、报价单、他人照片**
- [ ] 是否包含**第三方受版权保护的库文件**（如厂商未授权的封装库）
- [ ] 是否包含**未公开的比赛题目／规则文档**
- [ ] 电池型号、充电方案是否有安全风险描述（README 已加声明，按需补充）

---

## D. 仓库与发布

仓库地址：**<https://github.com/LinuxRedchen/RC_Board>**（分支 `main`，已推送）。

### D1. 已完成的

- [x] 本地 `git init -b main` 并完成首次提交
- [x] 推送 `main` 到远端
- [x] 根目录 `LICENSE` 的 `Source location` 填入仓库地址

### D2. 后续改板后推送

在**仓库根目录**执行：

```bash
tools/publish.sh LinuxRedchen/RC_Board
```

脚本会做：检查工作区是否干净 → 把 `owner/repo` 简写补成完整地址 → 绑定或更新 `origin` → `git push -u origin main`。
（已经绑好 `origin` 了，日常改动其实 `git push` 就够，脚本主要给换机器或换远端时用。）

> 凭据用 **Personal Access Token**（Settings → Developer settings → Personal access tokens，权限勾 `repo`），GitHub 早已不接受账号密码。

### D3. 发版

在**仓库根目录**执行，第一个参数是板卡路径：

```bash
tools/release.sh ESP32/ESP32RC-V1.2 --dry-run   # 先看会做什么
tools/release.sh ESP32/ESP32RC-V1.2             # 真发
```

脚本会做：从该板 `CHANGELOG.md` 抽当前版本小节 → 打 annotated tag（`esp32rc-v1.2`，板名前缀避免多板撞车）→ 推 tag → 用 `gh` 建 Release 并挂上 Gerber 与原理图 PDF。
没装 `gh` 时会打印安装命令和纯网页的操作步骤，照着点也行。

### 手动命令（脚本不好用时的兜底）

```bash
git ls-remote --get-url origin
git push -u origin main

TAG=esp32rc-v1.2
git tag -a $TAG -m "Release $TAG"
git push origin $TAG
gh release create $TAG \
  ESP32/ESP32RC-V1.2/hardware/pcb/ESP32RC-V1.2-Gerber.zip \
  ESP32/ESP32RC-V1.2/hardware/schematic/schematic-V1.2.pdf \
  --title "ESP32RC-V1.2 首版开源" \
  --notes-file ESP32/ESP32RC-V1.2/CHANGELOG.md
```

### 仓库设置

| 项 | 建议值 |
| --- | --- |
| Description | Open hardware: ESP32-S3 based RC mainboard for competition robots, dual battery, 5 power rails, 8 IO ports, 99×65 mm 4-layer PCB. |
| Topics | `esp32` `esp32-s3` `open-hardware` `easyeda` `pcb` `robot` `rc-car` `cern-ohl` |
| License | 选 `View license`（自定义），因为硬件/固件双许可 |
| Releases | tag `esp32rc-v1.2`，附 Gerber ZIP + 原理图 PDF 作为产物 |

---

## E. 加分项（可选）

- [ ] 录一段 30 秒装车视频，贴到 README 顶部
- [ ] 在 `docs/` 加 `assembly.md`：贴片顺序、钢网、回流曲线
- [ ] 给关键接口画一张 PNG 引脚印示图（比表格直观）
- [ ] 到 OSHWLab / Hackaday.io 同步一份，回链到 GitHub
- [ ] 加 `CITATION.cff`，方便别人引用
