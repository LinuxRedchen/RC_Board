# STM32 系列

[← 仓库总览](../README.md) · [目录规范](../docs/repo-structure.md)

**暂无板卡。** 这个目录是为后续 STM32 主控板预留的，结构沿用 ESP32 系列。

规划中的板卡放进对应子目录后，按 [目录规范](../docs/repo-structure.md) 补齐文件，并在根 `README.md` 的索引表里加一行：

```
STM32/
└── STM32RC-V1.0/
    ├── README.md
    ├── CHANGELOG.md
    ├── docs/
    ├── hardware/
    └── firmware/
```

> 目标芯片、外设选型等定了之后，把这一节替换成和 [ESP32/README.md](../ESP32/README.md) 一样的系列说明与板卡表格。
