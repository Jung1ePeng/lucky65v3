# Modified for pengjiang/lucky65-v3 on 2026-12-03. Include the board-local wireless module.

RGB_MATRIX_CUSTOM_USER = yes
RGBLIGHT_DRIVER = custom

include keyboards/leku/lucky65_v3/rgb_record/rgb_record.mk
include keyboards/leku/lucky65_v3/wls/wls.mk
include keyboards/leku/lucky65_v3/wireless/wireless.mk
