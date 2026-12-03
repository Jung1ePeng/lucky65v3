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

## 刷写与恢复

### 用到的工具

| 工具 | 用途 |
| --- | --- |
| Debian WSL、Git、QMK CLI、GNU Make 和 ARM GNU Toolchain | 获取源码和子模块，在 WSL 编译 WB32FQ95 的 `.bin`。 |
| Windows PowerShell 和 `Get-FileHash` | 执行刷写命令，核对文件大小和 SHA-256。 |
| [WB32 DFU Updater CLI](https://github.com/WestberryTech/wb32-dfu-updater) | 在 Windows 检测 DFU、读回、刷写和重启。实测使用 [QMK Flashutils Windows x64 包](https://github.com/qmk/qmk_flashutils/releases/tag/20260711)中的 `wb32-dfu-updater_cli.exe`。 |
| [QMK Toolbox](https://github.com/qmk/qmk_toolbox/releases) | 支持 WB32 DFU 的版本可作为图形刷写工具，也可用于安装 Windows 驱动。固件备份和独立读回校验使用 CLI。 |
| [VIA](https://usevia.app/) | 刷写前导出键位，刷写后按需导入本仓库的 VIA JSON 并恢复布局。 |

### 1. 进入 WB32 DFU

先从 VIA 的 **Save + Load** 导出布局。用 USB 数据线连接键盘并切到有线模式。按住 **Fn + 右 Shift**，再点按 **Esc**，这是默认键位的 **Reset / Bootloader** 组合键，也是本机实测使用的入口。当前板级代码在跳转 Bootloader 前会让持久配置失效，提前导出配置可避免丢失自定义键位。

在放有 `wb32-dfu-updater_cli.exe` 的 **Windows PowerShell** 目录执行：

```powershell
.\wb32-dfu-updater_cli.exe -l
```

确认输出为 `Found DFU: [0x342D:0xDFA0]`，记下同一行的 `devnum`。Windows 设备名通常为 `WB Device in DFU Mode`。如果仍只看到 `342D:E538`，键盘还在普通有线模式。如果设备管理器已看到 `342D:DFA0` 而 CLI 找不到设备，检查 WB32 的 WinUSB 驱动。只连接需要操作的那把键盘，确认设备后再继续。

### 2. 备份当前固件

本机主控通过 WB32 工具报告的内部 Flash 容量为 **256 KiB**，起始地址为 `0x08000000`。下面的大小来自这台实机，其他板子先确认容量。将 `$dev` 替换为上一步实际检测到的编号。

```powershell
$dev = 1
$tool = '.\wb32-dfu-updater_cli.exe'
& $tool -n $dev -U .\lucky65-v3-original.bin -Z 262144
& $tool -n $dev -U .\lucky65-v3-original-verify.bin -Z 262144
Get-Item .\lucky65-v3-original.bin, .\lucky65-v3-original-verify.bin |
    Select-Object Name, Length
Get-FileHash .\lucky65-v3-original.bin, .\lucky65-v3-original-verify.bin -Algorithm SHA256
```

继续前，确认两次读取都成功、文件均为 `262144` 字节且 SHA-256 一致。备份覆盖 WB32 主控内部 Flash。VIA 布局单独保存。备份时使用 `-U` 和 `-Z`，避免会自动解除读保护的 `-t`。

### 3. 写入、读回和重启

把 WSL 编译出的 `.bin` 复制到 Windows 可访问的目录，核对型号和编译时记录的 SHA-256。以下命令沿用备份步骤里的 `$tool` 和 `$dev`。如果设备重新插拔或重新进入 DFU，先用 `-l` 更新设备编号。

```powershell
$fw = Get-Item .\leku_lucky65_v3_default.bin
$expected = (Get-FileHash -LiteralPath $fw.FullName -Algorithm SHA256).Hash

& $tool -n $dev -s 0x08000000 -D $fw.FullName
if ($LASTEXITCODE -ne 0) { throw 'WB32 写入失败' }

$readback = Join-Path (Get-Location).Path 'lucky65-v3-readback.bin'
& $tool -n $dev -U $readback -Z $fw.Length
if ($LASTEXITCODE -ne 0 -or
    (Get-Item -LiteralPath $readback).Length -ne $fw.Length -or
    (Get-FileHash -LiteralPath $readback -Algorithm SHA256).Hash -ne $expected) {
    throw '刷后读回校验失败'
}

& $tool -n $dev -R
if ($LASTEXITCODE -ne 0) { throw 'WB32 重启失败' }
```

写入时应看到 `Download completed!`。读回校验通过并重启后，Windows 应重新识别 `342D:E538` 的普通有线键盘接口。随后测试有线输入和 VIA，再检查 2.4G、蓝牙、充电灯条和休眠唤醒。刷入的字节与文件一致，只能确认写入正确，实际行为要在键盘上检查。

如果用 QMK Toolbox 刷写，先选择编译出的 `.bin`，关闭 **Auto-Flash**，等日志识别出 **WB32 DFU** 后手动点 **Flash**。需要两次备份或刷后独立读回时，使用上面的 CLI 流程。

### 4. 恢复备份

重新进入 DFU 后，将上面写入流程里的 `$fw` 改成这把键盘自己的原固件备份。写入起始地址仍为 `0x08000000`，按备份文件的实际长度回读，核对哈希通过后再重启。本机曾成功回刷前 **128 KiB** 的原固件备份，刷后读回一致并恢复普通 USB 枚举。完整 **256 KiB** 镜像已经另存，尚未做整片回刷验证。

## 用 AI 辅助修改

在本仓库开一个工作分支，让 AI 先读 [AGENTS.md](AGENTS.md)。说明要改的行为、触发条件和需要验证的场景。例如：

> 把未充电且电量低于 30% 时的灯条红灯从 20% 调到 10%。保留其他电量状态、VIA 键码和无线休眠行为。用 README 指定的 QMK 主线提交编译，给出产物哈希，等我确认后再刷写。

## 源码归属与许可

原作者与许可声明保留在源码中。板级文件、无线代码的来源以及无法在 JSON 内添加注释的变更，见 [NOTICE.md](NOTICE.md)。对外发布固件时，在固件下载处一并提供该二进制所对应的完整构建源码和脚本。
