#include "ui.h"
#include "screens/boot_screen.h"
#include "screens/login_screen.h"
#include "screens/car_select_screen.h"
#include "screens/car_info_screen.h"
#include "common/ui_common.h"
#include <stdio.h>
#include <unistd.h>

static screen_type_t current_screen = SCREEN_BOOT;

void ui_init(void)
{
    printf("UI initialization started\n");
    
    // 创建启动屏幕
    boot_screen_create();
    current_screen = SCREEN_BOOT;
    
    printf("UI initialization completed, current screen: %d\n", current_screen);
}

void ui_switch_screen(screen_type_t screen_type)
{
    printf("Switching screen from %d to %d\n", current_screen, screen_type);
    
    // 移除当前屏幕
    switch(current_screen) {
        case SCREEN_BOOT:
            boot_screen_remove();
            break;
        case SCREEN_LOGIN:          // 新增
            login_screen_remove();
            break;
        case SCREEN_CAR_SELECT:
            car_select_screen_remove();
            break;
        case SCREEN_CAR_INFO:
            car_info_screen_remove();
            break;
        default:
            break;
    }
    
    // 短暂延迟，确保资源清理完成
    usleep(10000);
    
    // 创建新屏幕
    switch(screen_type) {
        case SCREEN_BOOT:
            boot_screen_create();
            break;
        case SCREEN_LOGIN:          // 新增
            login_screen_create();
            break;
        case SCREEN_CAR_SELECT:
            car_select_screen_create();
            break;
        case SCREEN_CAR_INFO:
            car_info_screen_create();
            break;
        default:
            printf("Unknown screen type: %d\n", screen_type);
            return;
    }
    
    current_screen = screen_type;
    printf("Screen switched successfully to: %d\n", current_screen);
}

void ui_set_car_model(const char* model)
{
    printf("Setting car model to: %s\n", model);
    
    // 如果当前不是车型信息屏幕，先切换到车型信息屏幕
    if (current_screen != SCREEN_CAR_INFO) {
        printf("Current screen is not car info, switching first...\n");
        ui_switch_screen(SCREEN_CAR_INFO);
    }
    
    // 设置车型
    car_info_screen_set_model(model);
}