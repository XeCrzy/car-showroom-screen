#include "lvgl/lvgl.h"

const lv_img_dsc_t loading_icon = {
    .header.always_zero = 0,
    .header.w = 64,
    .header.h = 64,
    .data_size = 64 * 64 * LV_COLOR_SIZE / 8,
    .header.cf = LV_IMG_CF_TRUE_COLOR, // 根据实际颜色格式调整
    .data = loading_icon_map, // 这是图片数据的数组
};