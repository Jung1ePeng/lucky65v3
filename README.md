# Lucky65 V3 firmware

Lucky65 V3 的独立板级固件源码，基于航晟科技公开的移植。本仓库维护与 **QMK 主线**的兼容性。板级目录包含键位布局、VIA 定义、电量灯逻辑和这块键盘需要的三模无线代码。

## 与原版的差异

| 功能 | 当前行为 |
| --- | --- |
| 无线空闲休眠 | 厂商默认档设为 60 分钟。蓝牙模块仍使用原有的 30 分钟参数，实际蓝牙连接保持时间取决于模块行为。 |
| 8 颗装饰灯 | 同时常亮。充电中为 10% 绿色，未充电且电量低于 30% 时为 20% 红色，电量在 30% 及以上时为 20% 偏白青色。 |
| 灯条控制 | 停用原装饰灯效果切换、亮度调节和临时预览键，保留这些键码的编号。无线休眠或关闭全局 RGB 时灯条随之熄灭。 |
| 左 Ctrl | 取消充电中和充满时的专用提示，保留普通按键背光和低电量提醒。 |

## 构建

先准备 [QMK 主线源码](https://github.com/qmk/qmk_firmware)和 [QMK 编译环境](https://docs.qmk.fm/newbs_getting_started)。已验证的主线提交为 `261e936c14c7b732a2fd6c9bd2a5ac4f405a987f`。在独立的 **QMK 源码根目录**执行以下命令，将 `/path/to/lucky65-v3` 换成本仓库路径。若目标已经有同名板级目录，先检查并保存其中的本地改动。

```bash
git submodule update --init --recursive
mkdir -p keyboards/leku
cp -a /path/to/lucky65-v3/keyboards/leku/lucky65_v3 keyboards/leku/
make leku/lucky65_v3:default
```

输出为 `leku_lucky65_v3_default.bin`。VIA 定义见 [lucky65_v3.json](keyboards/leku/lucky65_v3/lucky65_v3.json)。

主线构建已通过编译和链接，移植版尚未刷机验证。首次切换到主线构建前，请导出 VIA 布局并备份当前固件。QMK 主线的持久配置布局与原固件可能不同。

## 用 AI 辅助修改

在本仓库开一个工作分支，让 AI 先读 [AGENTS.md](AGENTS.md)。说明要改的行为、触发条件和需要验证的场景。例如：

> 把未充电且电量低于 30% 时的灯条红灯从 20% 调到 10%。保留其他电量状态、VIA 键码和无线休眠行为。用 README 指定的 QMK 主线提交编译，给出产物哈希，等我确认后再刷写。

## 源码归属与许可

原作者与许可声明保留在源码中。板级文件、无线代码的来源以及无法在 JSON 内添加注释的变更，见 [NOTICE.md](NOTICE.md)。对外发布固件时，在固件下载处一并提供该二进制所对应的完整构建源码和脚本。
