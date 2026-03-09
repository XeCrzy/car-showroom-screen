#ifndef UI_H
#define UI_H

#include "lvgl/lvgl.h"

// 屏幕类型枚举
typedef enum {
    SCREEN_BOOT,
    SCREEN_LOGIN,
    // SCREEN_GIF,
    SCREEN_CAR_SELECT,
    SCREEN_CAR_INFO
} screen_type_t;

// UI管理函数
void ui_init(void);
void ui_switch_screen(screen_type_t screen_type);
void ui_set_car_model(const char* model);

#endif