# 硬件文件

## 目录约定

| 目录 | 放什么 | 命名 |
| --- | --- | --- |
| `source/` | 立创EDA 专业版工程源文件（**唯一真源**） | `ESP32RC-V1.2.epro2` |
| `schematic/` | 原理图 PDF（彩色、含网络名） | `schematic-V1.2.pdf` |
| `pcb/` | Gerber 打包 + 分层文件 + 钻孔 | `ESP32RC-V1.2-Gerber.zip`、`gerber/` |
| `bom/` | 物料清单、坐标文件 | `bom-V1.2.csv`、`pick-place-V1.2.csv` |
| `3d/` | STEP / 结构文件 | `ESP32RC-V1.2.step` |

## 当前状态

| 文件 | 状态 |
| --- | --- |
| 原理图 PDF | ✅ `schematic/schematic-V1.2.pdf` |
| Gerber（4 层 + 钻孔 + 飞针） | ✅ `pcb/ESP32RC-V1.2-Gerber.zip`，说明见 [`pcb/README.md`](pcb/README.md) |
| 工程源文件 | ⚠️ `source/ESP32RC-V1.2.epro2` 已入库，但为 **AES 加密**，打开需密码（见 [`source/README.md`](source/README.md)） |
| 坐标文件（贴片用） | ❌ 待导出 |
| BOM | ❌ 待导出 |
| STEP | ❌ 待导出 |

导出步骤见 [`../docs/release-checklist.md`](../docs/release-checklist.md) A 节。

## 关于加密的源文件

`source/ESP32RC-V1.2.epro2` 已收录，但它是**加密**的：`project2.json`、4 张 `IMAGE/*.webp` 与内层 `*.epru`（8.9 MB）全部使用 WZ_AES 加密（ZIP `compress_type = 99`）。没有密码打不开，密码获取方式、包内结构、SHA-256 均见 [`source/README.md`](source/README.md)。

收录它的理由是「至少把作者发布的原件存档」，但它不解决「别人能改」。要让协作者能打开工程，仍需重新导出一份不加密的：

1. `文件 → 导出 → 立创EDA 源文件`
2. 弹窗中**不勾选**「设置密码 / 加密」
3. 覆盖 `source/ESP32RC-V1.2.epro2`，用 `unzip -l` 确认内部文件可正常列出

> Gerber + 原理图 PDF 已经把「能复刻」兜住，加密源文件只是存档；缺的一直是「能改」。
