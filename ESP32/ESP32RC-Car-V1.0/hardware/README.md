[← 板卡说明](../README.md)

# hardware · 硬件资料

| 目录 | 内容 | 状态 |
| --- | --- | --- |
| `source/` | 立创EDA 专业版工程源文件 | ✅ 已入库（**未加密**，1.8 MiB） |
| `schematic/` | 原理图 PDF | ❌ 待导出（现用 `docs/images/schematic-0*.png` 代替） |
| `pcb/` | Gerber、钻孔、渲染预览、下单参数 | ✅ 已入库（可直接下单；坐标文件待导出） |
| `bom/` | BOM + 完整网络表 | ✅ 已入库 |
| `3d/` | STEP 结构文件 | ❌ 待导出 |

## 已入库的两份数据

**`bom/BOM-ESP32RC-Car-V1.0.csv`** —— 73 行、158 个元件，按「值/型号 + 封装」合并，含位号与工程内备注。
其中 8 行标注「型号未标注」，是工程里本身没填型号的物料（`U8`、`Q2`、`D11`、`L2/L4`、`R43/R44`、`D6/D12`、`LED5/LED7`），采购前需要按实物补齐。

**`bom/netlist-ESP32RC-Car-V1.0.csv`** —— 完整网络表，107 个网络（62 个具名、45 个设计器自动命名的 `$1N…`），每个网络列出所有 `位号.焊盘`。
这张表是 `docs/pinout.md` 的数据来源，也是核对焊接/飞针测试的第一手依据。

## 怎么重新导出

见 [`../docs/release-checklist.md`](../docs/release-checklist.md) A 节，或直接看 [`source/README.md`](source/README.md)。

## 命名约定

```
hardware/schematic/schematic-V1.0.pdf
hardware/pcb/ESP32RC-Car-V1.0-Gerber.zip
hardware/pcb/pick-place-V1.0.csv
hardware/3d/ESP32RC-Car-V1.0.step
```

`tools/release.sh` 按 `pcb/*.zip`、`schematic/*.pdf`、`bom/*.csv`、`3d/*.step` 收集产物，文件名不必逐字一致，扩展名对上即可。
