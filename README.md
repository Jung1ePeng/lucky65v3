# Lucky65 V3 firmware

Lucky65 V3 板级源码，基于航晟科技公开的 QMK 移植，使用 QMK 主线作为首选构建环境。板内 wireless 目录提供这块键盘所需的三模、低功耗和 Raw HID 转发。

## 构建

先准备带完整子模块的 QMK 源码和其编译环境。以下命令在 **QMK 源码根目录**执行，`/path/to/lucky65-v3` 换成本仓库路径。在航晟科技的 checkout 中执行前，请先保存同名板级目录里的本地改动。

```bash
git submodule update --init --recursive
mkdir -p keyboards/leku
cp -a /path/to/lucky65-v3/keyboards/leku/lucky65_v3 keyboards/leku/
make leku/lucky65_v3:default
```

输出为 `leku_lucky65_v3_default.bin`。VIA 定义在 `keyboards/leku/lucky65_v3/lucky65_v3.json`。

| QMK 基线 | 已验证编译的提交 |
| --- | --- |
| [QMK 主线](https://github.com/qmk/qmk_firmware) | `261e936c14c7b732a2fd6c9bd2a5ac4f405a987f` |
| [航晟科技](https://github.com/hangshengkeji/qmk_firmware) | `3164abd395cd9396c54d6a7df4a03af3db45b8e2` |

两套基线均通过默认固件编译和链接。移植版尚未做实机测试。QMK 主线的持久配置布局有变化，切换基线前请先备份 VIA 布局和原固件。

板级源码与无线模块源自 [航晟科技的 QMK 仓库](https://github.com/hangshengkeji/qmk_firmware/tree/3164abd395cd9396c54d6a7df4a03af3db45b8e2)，保留其许可和源码归属。
