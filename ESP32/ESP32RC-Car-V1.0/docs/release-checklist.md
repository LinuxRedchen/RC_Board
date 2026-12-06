[← 板卡说明](../README.md) · [ESP32RC-V1.2 发布清单](../../ESP32RC-V1.2/docs/release-checklist.md)

# 本板开源发布检查清单

照着走一遍，这块板就是「能给别人看、别人能复刻」的状态。仓库级结构见 [`../../../docs/repo-structure.md`](../../../docs/repo-structure.md)。

## A. 从立创EDA 导出（当前最缺的一块）

打开 `hardware/source/ESP32RC-Car-V1.0.epro2`，按下面的路径导出：

| # | 操作路径 | 目标文件 | 放到 | 状态 |
| --- | --- | --- | --- | --- |
| 1 | `文件 → 导出 → 立创EDA 源文件`（**不要勾选加密**） | `ESP32RC-Car-V1.0.epro2` | `hardware/source/` | ✅ 已入库（未加密） |
| 2 | `文件 → 导出 → 原理图 PDF`（彩色、含位号与网络名） | `schematic-V1.0.pdf` | `hardware/schematic/` | ❌ 待导出 |
| 3 | `制造 → 一键 PCB 制造文件`（全部层 + 钻孔，打包 ZIP） | `ESP32RC-Car-V1.0-Gerber.zip` | `hardware/pcb/` | ✅ 已入库（687 KB / 17 文件，参数见 `pcb/README.md`） |
| 4 | `文件 → 导出 → 坐标文件（Pick and Place）` | `pick-place-V1.0.csv` | `hardware/pcb/` | ❌ 待导出 |
| 5 | `文件 → 导出 → 3D 模型（STEP）` | `ESP32RC-Car-V1.0.step` | `hardware/3d/` | ❌ 待导出 |

> 第 1、3 步已完成：`.epro2` 是**未加密**版本，Gerber 已入库并实测过板框、线宽、孔径，改板后只需替换 Gerber 与坐标文件。

导出后自检：

- [ ] `schematic-V1.0.pdf` 放大 200% 仍能看清位号与网络名
- [x] Gerber ZIP 里层数与层名正确（顶层 / 内层 ×2 / 底层 / 丝印 / 阻焊 / 钢网 / 钻孔）—— 已用 `tools/gerber_preview.py` 渲染核对，见 `hardware/pcb/gerber-preview.png`
- [ ] 坐标文件元件数量与 BOM 一致（158 个）
- [ ] STEP 打开后板框尺寸约 99.9 × 76.1 mm

## B. 补齐未标注的型号

BOM 里有 8 行写着「型号未标注」，采购前必须确认：

- [ ] `U8` USB 转串口（按封装疑似 CH343P）
- [ ] `Q2` 双 N-MOSFET（电机电源软开关）
- [ ] `D11` SMA 二极管
- [ ] `L2 / L4` 电感值（工程里只有封装，没有值）
- [ ] `R43 / R44`（1206，1% 电阻）
- [ ] `D6 / D12`（SMA 5A 40V）
- [ ] `U13` 已按 `GT-USB-7010ASV` 补过，核对一次
- [ ] `LED5 / LED7` 已按「翠绿 LED」补过，核对一次

填完直接改 `hardware/bom/BOM-ESP32RC-Car-V1.0.csv`，并同步 `docs/hardware.md` 第 7 节的「已知问题」。

## C. 校验一次电气事实

以下几条是**从网络表读出来的**，建议上电前实测确认：

- [ ] `H4`/`H5` 的 1 脚是 `M1O2`/`M2O2`、6 脚是 `M1O1`/`M2O1`（丝印逆序）
- [ ] `H8` 跳线：1=3.3 V、2=`M_VCC`、3=5 V
- [ ] `U15` 的 `OE`（19 脚）接地，`VCC` 为 3.3 V
- [ ] `R39/R40/R41` 三颗 0 Ω 实际焊了（否则三地不连通）
- [ ] `U19` 输出是 `VCC_5V`、`U14` 输出经 `D7` 才是 `STEER_5V`

## D. 发版

在**仓库根目录**执行：

```bash
# 先看会做什么
tools/release.sh ESP32/ESP32RC-Car-V1.0 --dry-run

# 真发（tag 由目录名生成：esp32rc-car-v1.0）
tools/release.sh ESP32/ESP32RC-Car-V1.0
```

脚本会从本板 `CHANGELOG.md` 抽当前版本小节作为 Release 说明，打 tag 并推送，然后用 `gh` 建 Release，把约定目录里的产物挂上去（`pcb/*.zip`、`schematic/*.pdf`、`bom/*.csv`、`3d/*.step`）。
**没有 `gh` 时**脚本会打印安装命令和纯网页操作步骤。

### 手动兜底

```bash
TAG=esp32rc-car-v1.0
git tag -a $TAG -m "Release $TAG"
git push origin $TAG
gh release create $TAG \
  ESP32/ESP32RC-Car-V1.0/hardware/pcb/ESP32RC-Car-V1.0-Gerber.zip \
  ESP32/ESP32RC-Car-V1.0/hardware/schematic/schematic-V1.0.pdf \
  --title "ESP32RC-Car-V1.0 首版开源" \
  --notes-file ESP32/ESP32RC-Car-V1.0/CHANGELOG.md
```

## E. 还没闭合的

- [ ] 坐标文件 / STEP / 原理图 PDF（都在 A 节；Gerber 已完成）
- [ ] BOM 的 8 处未标注型号
- [ ] 仓库 About 的 Description 与 Topics 需要补上这块板的关键词（`esp32-s3` `motor-driver` `at8236` `robot-car`）
