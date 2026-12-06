# 仓库变更记录

这里只记**仓库级**的变更：目录结构、新增板卡、许可调整、工具脚本。

单块板的硬件改动记在各自的 `CHANGELOG.md`，例如 [ESP32/ESP32RC-V1.2/CHANGELOG.md](ESP32/ESP32RC-V1.2/CHANGELOG.md)。

格式参考 [Keep a Changelog](https://keepachangelog.com/zh-CN/1.1.0/)。

---

## [2026-12-06]

### 新增

- 新增板卡 **[ESP32RC-Car-V1.0](ESP32/ESP32RC-Car-V1.0/)**（ESP32-S3，99.9 × 76.1 mm 四层板，158 个元件）：Car 系列首块**驱控一体**板，双路 AT8236 电机驱动 + 双路编码器接口 + 双舵机 + 6 路循迹 + 板载 LSM6DSR IMU + 0.96″ OLED + 红外收发 + 手柄 USB 口
- `ESP32/ESP32RC-Car-V1.0/docs/`：`pinout.md`（41 脚模组表 + H4/H5 电机编码器 + 传感器 + 舵机 + 按键 + 电源网络速查）、`hardware.md`（叠层、5 条电源轨、三地单点共地）、`getting-started.md`（PlatformIO / Arduino IDE / 下载模式）、`release-checklist.md`
- `ESP32/ESP32RC-Car-V1.0/hardware/`：未加密工程源文件 `ESP32RC-Car-V1.0.epro2`、`BOM-ESP32RC-Car-V1.0.csv`（73 行 / 158 元件）、`netlist-ESP32RC-Car-V1.0.csv`（107 网络）
- `ESP32/ESP32RC-Car-V1.0/hardware/pcb/`：**可直接下单的 Gerber 包**（687 KB / 17 文件）+ 解压后的 `gerber/` + Gerber 渲染预览 + 下单参数与实测数据说明
- `ESP32/ESP32RC-Car-V1.0/docs/images/`：PCB 预览、原理图 4 页（主控 / 电源 / 驱动 / 引脚）、手绘功能框图 SVG
- `ESP32/ESP32RC-Car-V1.0/firmware/examples/pinout_test/`：引脚自检例程（I²C 扫 OLED、读 IMU `WHO_AM_I`、按键 / 编码器 / 循迹状态打印，可选电机与舵机测试）

### 变更

- 根 `README.md` / `README.en.md`、`ESP32/README.md` 的板卡索引补入 Car 板一行，目录树同步为「一系列、多板卡」
- 根 README 顶部外观图改为双板并排

### 说明

- 与 V1.2 的加密工程包不同，Car 板的 `.epro2` **未加密**，拿到即可打开修改，无需密码
- Car 板 Gerber 已入库，可直接打板（4 层 1.6 mm 沉金）；仍缺原理图 PDF、STEP、坐标文件，导出步骤见 `hardware/source/README.md`

---

## [2026-11-28]

### 新增

- 仓库建立，首版开源：**ESP32RC-V1.2 主控板**（ESP32-S3，99 × 65 mm 四层板），含原理图 PDF、嘉立创一键下单 Gerber、逐脚引脚定义、功能框图与 PlatformIO 自检例程
- 根 `README.md` / `README.en.md`：仓库总览 + 板卡索引
- `docs/repo-structure.md`：目录规范、命名规则、新增板卡流程
- `tools/publish.sh`：绑定远端并推送 `main`
- `tools/release.sh`：按板卡打 tag 并发布 Release
- `tools/gerber_preview.py`：Gerber → PNG 渲染，用于校验导出完整性

### 变更

- 目录结构改为 **「系列 / 板卡」两级**：`ESP32/ESP32RC-V1.2/`。原根目录下的 `docs/`、`hardware/`、`firmware/` 整体迁入板卡目录，git 历史通过 `git mv` 保留
- `LICENSE` / `LICENSE-CODE` 固定在根目录，覆盖全部板卡；板卡 README 改用相对链接引用，不再各存一份
- `tools/release.sh` 改为接收板卡路径，tag 由板卡目录名生成（`ESP32RC-V1.2` → `esp32rc-v1.2`），避免多板共存时 tag 冲突
- 板卡的 `CHANGELOG.md` 下移到板内，根 `CHANGELOG.md` 只记仓库级变更

### 规划

- `STM32/` 目录已预留，结构沿用 ESP32 系列
