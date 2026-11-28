# PCB 打板文件（Gerber）

本文档描述 `pcb/` 目录下的生产文件与打样参数，可直接用于嘉立创 / JLCPCB、PCBWay 等厂下单。

## 目录

| 路径 | 说明 |
| --- | --- |
| `ESP32RC-V1.2-Gerber.zip` | **一键下单包**（嘉立创「上传 Gerber」直接选它） |
| `gerber/` | 上包解压后的原始文件，便于版本对比与二次处理 |

`gerber/` 内共 17 个文件，与嘉立创导出格式一一对应：

| 文件 | 层 | 说明 |
| --- | --- | --- |
| `Gerber_TopLayer.GTL` | L1 | 顶层线路 + 覆铜 |
| `Gerber_InnerLayer1.G1` | L2 | **完整 GND 平面** |
| `Gerber_InnerLayer2.G2` | L3 | **分割电源平面**（多网络大铜皮） |
| `Gerber_BottomLayer.GBL` | L4 | 底层线路 + 覆铜 |
| `Gerber_TopSilkscreenLayer.GTO` | L1 | 顶层丝印（板名、接口名、指示灯说明） |
| `Gerber_BottomSilkscreenLayer.GBO` | L4 | 底层丝印（仅板名） |
| `Gerber_TopSolderMaskLayer.GTS` | L1 | 顶层阻焊开窗 |
| `Gerber_BottomSolderMaskLayer.GBS` | L4 | 底层阻焊开窗 |
| `Gerber_TopPasteMaskLayer.GTP` | L1 | 顶层钢网（仅 SMT 贴片用） |
| `Gerber_BoardOutlineLayer.GKO` | — | 板框 |
| `Gerber_DocumentLayer.GDL` | — | 文档层（装配参考） |
| `Gerber_DrillDrawingLayer.GDD` | — | 钻孔图（给厂内看，非生产层） |
| `Drill_PTH_Through.DRL` | — | 金属化孔（含过孔） |
| `Drill_PTH_Through_Via.DRL` | — | 过孔单独一份（内容与上者重复，嘉立创导出惯例） |
| `Drill_NPTH_Through.DRL` | — | 非金属化孔 |
| `FlyingProbeTesting.json` | — | 飞针测试点数据 |
| `PCB下单流程.txt` | — | 立创下单指引链接 |

## 板子物理参数（从 Gerber 实测）

| 项 | 值 | 来源 |
| --- | --- | --- |
| 外形尺寸 | **99.0 × 65.0 mm** | `BoardOutlineLayer.GKO` 坐标范围 |
| 四角 | R0.5 mm 圆角 | GKO 圆弧段 |
| 板边缺口 | 顶边 X 4.73–6.72 mm 处，深 0.39 mm、宽 2.0 mm | GKO 折线 |
| 层数 | **4 层** | 内层 G1/G2 存在 |
| 安装孔 | 4 × **Ø3.1 mm**（M3 过孔），孔心距 **90.11 × 56.13 mm** | `Drill_PTH_Through.DRL` T12 |
| 金属化孔 | 155 个（不含过孔），Ø0.50–3.10 mm | 同上，T02–T12 |
| 过孔 | 199 个，**Ø0.305 mm 钻孔 / Ø0.61 mm 焊盘**（环宽 0.15 mm） | `Drill_PTH_Through_Via.DRL` + G1/G2 焊盘 |
| 非金属化孔 | 18 个，Ø0.6 / Ø0.8 mm | `Drill_NPTH_Through.DRL` |
| 最小线宽 | **0.20 mm**（8 mil） | GTL/GBL 最小 C 型光圈 0.2000 |
| 覆铜区数量 | 顶层 317、底层 74 | Gerber 头部 `Copper Areas` |

### 叠层

```
L1  顶层信号 + 覆铜
L2  GND 平面（整层未分割）
L3  电源平面（按网络分割为多块铜皮）
L4  底层信号 + 覆铜
```

> 2 层地/电源平面 + 顶层大面积覆铜，舵机、继电器的回流路径基本不用额外考虑。**改板时不要为了走线把 L2 挖断**——一旦出现长缝，跨缝信号的回流会绕远，容易在大电流动作瞬间复位。

## 打样参数（下单时填）

Gerber 里不含板厚、铜厚、阻焊颜色、表面处理这些工艺参数，需要在下单页面填：

| 参数 | 建议值 | 备注 |
| --- | --- | --- |
| 板厚 | 1.6 mm | 与 V1.2 实物一致 |
| 铜厚 | 1 oz（35 µm） | 舵机电流大时可升 2 oz，需厂家确认最小线宽余量 |
| 阻焊颜色 | 蓝色 | 与实物一致；其他颜色不影响功能 |
| 丝印颜色 | 白色 | |
| 表面处理 | 沉金（ENIG） | 细间距焊盘更好上锡；喷锡亦可，成本更低 |
| 过孔处理 | 盖油（Tented） | 本板过孔均为盖油设计 |
| 板材 | FR-4，Tg 150 及以上 | |
| 出货形式 | 单片不拼板 | 如需 SMT 贴片，选「拼板 + 工艺边」，见下 |

### 最小工艺余量

| 项 | 本板值 | 嘉立创标准工艺下限 | 余量 |
| --- | --- | --- | --- |
| 线宽 | 0.20 mm | 0.10 mm（1 oz） | 充裕 |
| 过孔钻孔 | 0.305 mm | 0.20 mm（1 oz） | 充裕 |
| 过孔环宽 | 0.15 mm | 0.13 mm | 偏紧，别再用 0.3/0.6 以下 |
| 孔壁到铜 | 未测 | 0.20 mm | — |

结论：**标准四层板工艺即可，不需要加钱选高精度**。

## 下单步骤（嘉立创）

1. 打开 <https://www.jlc.com>（或嘉立创下单助手）→ PCB 下单 → 上传 Gerber。
2. 选 `ESP32RC-V1.2-Gerber.zip`，系统自动识别 4 层、99 × 65 mm。
3. 按上表填工艺参数；`Gerber_DrillDrawingLayer.GDD` 若被提示为「多余文件」，忽略即可。
4. 下单前核对预览图：丝印里的板名应为 **天工芯锐 RC 一代 V1.2**。
5. SMT 贴片需要另外提供 BOM 与坐标文件——这两份尚未导出，见 [`../../docs/release-checklist.md`](../../docs/release-checklist.md)。

## 关于源文件密码

工程源文件（`.epro2`）不是公开的，作者声明**关注抖音号 `51929033026` 获取解压密码**。

> 这个方式对复刻者不友好：别人拿到加密包也打不开。更好的做法是用立创EDA 专业版重新导出**不加密**的源文件放到 `../source/`，步骤见 [`../README.md`](../README.md)。

## 已核对 / 未核对

| 项 | 状态 |
| --- | --- |
| Gerber 完整性（17 文件、4 层、钻孔齐全） | ✅ 已逐层解析验证 |
| 板框尺寸与安装孔位 | ✅ 从 GKO / DRL 实测 |
| 最小线宽 / 孔径 | ✅ 从光圈表统计 |
| DRC（间距、短路） | ❌ 未跑，建议导入 KiCad/gerbv 或下单页在线检查复核 |
| 板厚 / 铜厚 / 表面处理 | ⚠️ Gerber 不含，按上表填或按实物确认 |

## 预览

![PCB 叠层预览](../../docs/images/pcb-preview.png)

> 红=顶层铜，蓝=底层铜，白=顶层丝印，黄=板框。此图由仓库脚本从 Gerber 直接渲染，可作为文件完整性的直观证据。
