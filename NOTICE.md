# 源码来源与修改声明

本仓库的源代码以航晟科技 QMK 仓库的 [`3164abd395cd9396c54d6a7df4a03af3db45b8e2`](https://github.com/hangshengkeji/qmk_firmware/tree/3164abd395cd9396c54d6a7df4a03af3db45b8e2) 为来源。V3 板级文件最初随提交 [`7dc0472`](https://github.com/hangshengkeji/qmk_firmware/commit/7dc04721038151286ba6f9888ec7102aa3928d06) 公开。

| 本仓库路径 | 来源 |
| --- | --- |
| `keyboards/leku/lucky65_v3/` 下的板级文件 | 上游 [`keyboards/leku/lucky65_v3/`](https://github.com/hangshengkeji/qmk_firmware/tree/3164abd395cd9396c54d6a7df4a03af3db45b8e2/keyboards/leku/lucky65_v3) |
| `keyboards/leku/lucky65_v3/wireless/` | 上游 [`keyboards/linker/wireless/`](https://github.com/hangshengkeji/qmk_firmware/tree/3164abd395cd9396c54d6a7df4a03af3db45b8e2/keyboards/linker/wireless)，移入板级目录便于独立构建 |

原版权和文件级许可声明保留。根目录 [LICENSE](LICENSE) 是 GNU GPL v2 正文，多数 C 源码和头文件标注 `GPL-2.0-or-later`。部分上游 JSON、构建文件和板级文件缺少独立许可标记，本仓库沿用上游已有声明。

## 2026-12-03 的修改

已修改的 C、头文件和 Makefile 在文件内标注了变更和日期。以下 JSON 使用严格格式，修改声明记录在这里：

- `keyboard.json` 新增并保留曾用于灯条亮度和预览的内部键码编号。当前固件对这些编号不执行动作。
- `lucky65_v3.json` 将原装饰灯效果切换和开关键标为保留，并补列原固件键码以保持 VIA 编号对应。亮度和预览键不出现在当前 VIA 定义里。
- 上游无线目录的 `md_raw.h` 已移除。Raw HID 转发用 `md_raw.c` 的链接包装实现，无需依赖 QMK 源码行号。
