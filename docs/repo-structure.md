# 仓库目录规范

这个仓库要装的不止一块板：ESP32 之后还会有 STM32，可能还有别的。为了让新增板卡时不用动根目录、别人也能立刻找到东西，结构固定成下面这样。

## 1. 层级

```
RC_Board/
├── README.md              仓库总览 + 板卡索引（唯一需要随新增板卡更新的根文件）
├── README.en.md
├── CHANGELOG.md           仓库级变更：结构、新增板卡、许可调整
├── CONTRIBUTING.md
├── LICENSE / LICENSE-CODE 全仓库统一许可
├── docs/                  仓库级文档（本文件）
├── tools/                 仓库级脚本，与具体板卡无关
├── ESP32/                 ← 一级目录 = 芯片系列
│   ├── README.md          系列索引
│   └── ESP32RC-V1.2/      ← 二级目录 = 一块板（含版本号）
│       ├── README.md
│       ├── README.en.md
│       ├── CHANGELOG.md   这块板自己的版本历史
│       ├── docs/
│       ├── hardware/
│       └── firmware/
└── STM32/
```

**只有两层**。不要再往下分 `v1/`、`v2/` 之类的中间层——版本号就在板卡目录名里。

## 2. 命名

| 对象 | 规则 | 示例 |
| --- | --- | --- |
| 系列目录 | 芯片家族，全大写 | `ESP32`、`STM32`、`RP2040` |
| 板卡目录 | `<系列>RC-V<主>.<次>` | `ESP32RC-V1.2` |
| 板内文件 | `<板名>-<版本>-<类型>.<ext>` | `ESP32RC-V1.2-Gerber.zip` |
| Git tag | `<板卡目录名小写>`，去掉 `V` 的点号 | `esp32rc-v1.2` |
| 固件宏 | `PIN_<接口>_<信号>` | `PIN_STEER_PWM` |

tag 带板卡前缀是为了以后多板共存——`v1.2` 这种写法用两块板就撞车了。

## 3. 一块板必须包含什么

```
<系列>/<板卡>/
├── README.md                 我是什么、有什么特性、怎么用、复刻注意什么
├── README.en.md              英文版（至少特性表要对齐）
├── CHANGELOG.md              本板的版本历史与已知问题
├── docs/
│   ├── hardware.md           板卡参数、电源架构、接口清单
│   ├── pinout.md             逐脚引脚定义（必须有）
│   ├── getting-started.md    烧录 / 上电流程
│   ├── release-checklist.md  这块板的发布前检查
│   └── images/               板卡图、框图
├── hardware/
│   ├── source/               EDA 工程源文件，**不加密**
│   ├── schematic/            原理图 PDF
│   ├── pcb/                  Gerber 一键下单包 + 分层文件
│   ├── bom/                  BOM、坐标文件
│   └── 3d/                   STEP / 结构
└── firmware/                 至少一个能编译通过的最小例程
```

可以少，但不能乱。缺的东西在 `release-checklist.md` 里标 ❌，别用假数据填。

## 4. 板卡状态

根 `README.md` 的索引表里用三种标记：

| 标记 | 含义 | 前提 |
| --- | --- | --- |
| ✅ 可打板 | 别人下载 Gerber 就能下单 | 已打样验证、Gerber + 原理图 PDF 入库 |
| 🚧 设计中 | 文件还不全 | 原理图阶段或未验证 |
| 📦 已归档 | 仅存档 | 明确不再维护，README 顶部注明替代型号 |

## 5. 新增一块板

1. 建目录：`mkdir -p <系列>/<板卡>/{docs/images,hardware/{source,schematic,pcb,bom,3d},firmware}`
2. 复制现有板的 `README.md` / `docs/` / `release-checklist.md` 作为骨架，改掉板名、型号、参数。
3. 导出硬件文件填入 `hardware/`，逐项过一遍 `release-checklist.md`。
4. 在**根 `README.md` 的板卡索引表**里加一行；在 `<系列>/README.md` 里也加一行。
5. 在**根 `CHANGELOG.md`** 的「新增板卡」下记一笔。
6. 提交后发版：

```bash
tools/release.sh <系列>/<板卡> --dry-run
tools/release.sh <系列>/<板卡>
```

`release.sh` 会自动从该板的 `CHANGELOG.md` 抽说明、收集 `hardware/` 下的 Gerber 与原理图 PDF，tag 用板卡目录名生成。

## 6. 文件与许可归属

- `LICENSE`、`LICENSE-CODE` 在根目录，**覆盖全部板卡**，板卡目录里不再各放一份。板卡 README 里用 `../../LICENSE` 链接引用。
- 如果某块板需要不同许可（比如合作方要求），在该板目录下放自己的 `LICENSE` 覆盖，并在板卡 README 里明确写出「本板不适用根许可」。
- 大文件（Gerber ZIP、STEP、PDF）直接入库即可，单文件控制在 50 MB 以内；超过就走 Release 附件。
