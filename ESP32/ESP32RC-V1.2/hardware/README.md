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
| 工程源文件 | ⚠️ 现有 `.epro2` 为 AES 加密，需重新导出未加密版本 |
| 坐标文件（贴片用） | ❌ 待导出 |
| BOM | ❌ 待导出 |
| STEP | ❌ 待导出 |

导出步骤见 [`../docs/release-checklist.md`](../docs/release-checklist.md) A 节。

## 关于加密的源文件

作者发布的工程包（`.epro2`）是**加密**的：内层 `project2.json` 与 `*.epru` 使用 WZ_AES 加密，没有密码无法解析——对开源仓库来说等同于空文件。密码获取方式与重导步骤见 [`source/README.md`](source/README.md)。

但对开源项目来说，更合理的做法是直接重新导出一份不加密的：

1. `文件 → 导出 → 立创EDA 源文件`
2. 弹窗中**不勾选**「设置密码 / 加密」
3. 导出后把 `.epro2` 拖进 `source/`，用 `unzip -l` 确认内部文件可正常列出

> 本仓库因此没有收录加密的 `.epro2`——放一个别人打不开的文件没有意义。Gerber 与原理图 PDF 已经把「能复刻」这件事兜住了，缺的只是「能改」。
