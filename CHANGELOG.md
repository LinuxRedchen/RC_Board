# 仓库变更记录

这里只记**仓库级**的变更：目录结构、新增板卡、许可调整、工具脚本。

单块板的硬件改动记在各自的 `CHANGELOG.md`，例如 [ESP32/ESP32RC-V1.2/CHANGELOG.md](ESP32/ESP32RC-V1.2/CHANGELOG.md)。

格式参考 [Keep a Changelog](https://keepachangelog.com/zh-CN/1.1.0/)。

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
