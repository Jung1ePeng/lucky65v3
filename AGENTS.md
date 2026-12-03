# Lucky65 V3 开发说明

## 修改范围

- 在 `keyboards/leku/lucky65_v3/` 中修改板级代码，使用 [README](README.md) 指定的 QMK 主线版本验证。调用接口有冲突时，以 QMK 主线为准，优先在板级目录适配。
- 电量灯颜色与亮度在 `rgb_record/rgb_rgblight.c`，充电状态和灯条启用条件在 `lucky65_v3.c`。无线空闲计时涉及 `config.h`、`wls/wls.h` 和 `wireless/lowpower.c`。
- 变更 VIA 键码时，同时核对 `keyboard.json` 与 `lucky65_v3.json` 的对应关系。新增键码放在末尾，保留已分配过的键码编号。
- 保留上游版权和 SPDX 标记。修改上游文件时记录改动和日期。严格 JSON 的修改记在 [NOTICE.md](NOTICE.md)。

## 验证和交付

- 将板级目录复制到独立的 QMK 主线 checkout，从 QMK 根目录执行 `make leku/lucky65_v3:default`。记录 QMK 提交、编译命令和产物 SHA-256。
- 汇报时分别说明编译、刷后读回校验和实机测试的结果。灯光变更需要实机核对颜色和充电行为，无线变更需要测试 2.4G 与蓝牙的连接、休眠和唤醒。
- 执行刷写前先确认目标设备进入 WB32 DFU，并核对固件型号和哈希。用户要求刷写后，再写入、读回校验并确认重启枚举。
- 提交前检查差异，提交板级源码和相关文档。原厂 Flash 备份、配置导出、构建产物和凭据保存在仓库外。
