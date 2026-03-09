#include "gif_screen.h"
#include "../ui.h"
#include <stdio.h>
#include "lvgl/lvgl.h"

static lv_obj_t *gif_screen = NULL;
static lv_obj_t *gif_obj = NULL;
static lv_obj_t *tip_label = NULL;
static lv_timer_t *tip_timer = NULL;

/* 定时器回调函数 - 3秒后显示提示文字 */
static void tip_timer_cb(lv_timer_t *timer)
{
    printf("DEBUG: Timer callback - showing tip label\n");
    
    if (tip_label) {
        lv_obj_clear_flag(tip_label, LV_OBJ_FLAG_HIDDEN);
        printf("DEBUG: Tip label is now visible\n");
    }
    
    // 定时器只需要执行一次
    lv_timer_del(timer);
    tip_timer = NULL;
}

/* 点击进入事件 */
static void event_cb(lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    printf("DEBUG: Screen event received: %d\n", code);
    
    if(code == LV_EVENT_CLICKED) {
        printf("DEBUG: GIF screen clicked, switching to car select screen\n");
        
        // 删除定时器（如果还在运行）
        if (tip_timer) {
            lv_timer_del(tip_timer);
            tip_timer = NULL;
        }
        
        // 直接切换屏幕
        ui_switch_screen(SCREEN_CAR_SELECT);
    }
}

void gif_screen_create(void)
{
    printf("=== Creating REAL GIF Screen ===\n");
    printf("DEBUG: Using real GIF file (529KB)\n");

    // 1. 创建屏幕对象
    gif_screen = lv_obj_create(NULL);
    if (!gif_screen) {
        printf("ERROR: Failed to create screen object\n");
        return;
    }
    
    // 设置屏幕属性
    lv_obj_set_size(gif_screen, LV_HOR_RES, LV_VER_RES);
    lv_obj_clear_flag(gif_screen, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_style_bg_color(gif_screen, lv_color_black(), 0);
    
    // 添加点击事件
    lv_obj_add_event_cb(gif_screen, event_cb, LV_EVENT_CLICKED, NULL);
    printf("DEBUG: Screen object created and configured\n");

    // 2. 创建并配置GIF对象
    printf("DEBUG: Creating real GIF object...\n");
    gif_obj = lv_img_create(gif_screen);
    
    if (gif_obj) {
        printf("DEBUG: GIF object created successfully\n");
        lv_obj_center(gif_obj);
        
        // 设置GIF源文件
        printf("DEBUG: Setting REAL GIF source: S:/image/car.gif\n");
        lv_img_set_src(gif_obj, "S:/image/car.gif");
        printf("DEBUG: REAL GIF source set - animation should start playing\n");
        
        printf("DEBUG: Waiting for GIF to load and play...\n");
    } else {
        printf("ERROR: Failed to create GIF object\n");
        
        // 创建备用内容
        lv_obj_t *placeholder = lv_obj_create(gif_screen);
        lv_obj_set_size(placeholder, 300, 200);
        lv_obj_center(placeholder);
        lv_obj_set_style_bg_color(placeholder, lv_palette_main(LV_PALETTE_RED), 0);
        lv_obj_set_style_radius(placeholder, 20, 0);
        
        lv_obj_t *error_label = lv_label_create(placeholder);
        lv_label_set_text(error_label, "GIF Load Failed\nUsing Placeholder");
        lv_obj_set_style_text_color(error_label, lv_color_white(), 0);
        lv_obj_set_style_text_align(error_label, LV_TEXT_ALIGN_CENTER, 0);
        lv_obj_center(error_label);
        printf("DEBUG: Created placeholder due to GIF creation failure\n");
    }

    // 3. 创建提示标签（初始隐藏）
    printf("DEBUG: Creating tip label...\n");
    tip_label = lv_label_create(gif_screen);
    if (tip_label) {
        lv_label_set_text(tip_label, "点击屏幕任意位置进入车型选择界面");
        lv_obj_set_style_text_color(tip_label, lv_color_white(), 0);
        lv_obj_set_style_text_font(tip_label, &lv_font_montserrat_20, 0);
        lv_obj_set_style_bg_opa(tip_label, LV_OPA_50, 0);
        lv_obj_set_style_pad_all(tip_label, 10, 0);
        lv_obj_align(tip_label, LV_ALIGN_BOTTOM_MID, 0, -20);
        lv_obj_add_flag(tip_label, LV_OBJ_FLAG_HIDDEN);
        printf("DEBUG: Tip label created (currently hidden)\n");
    } else {
        printf("ERROR: Failed to create tip label\n");
    }

    // 4. 创建3秒定时器显示提示
    printf("DEBUG: Creating 3-second timer...\n");
    tip_timer = lv_timer_create(tip_timer_cb, 3000, NULL);
    if (tip_timer) {
        printf("DEBUG: Timer created successfully\n");
    } else {
        printf("ERROR: Failed to create timer\n");
    }

    // 5. 加载屏幕
    lv_scr_load(gif_screen);
    printf("=== REAL GIF Screen Creation Completed ===\n");
    printf("DEBUG: Screen should now be visible with REAL GIF animation\n");
}

void gif_screen_remove(void)
{
    printf("=== Removing REAL GIF Screen ===\n");
    
    // 1. 先删除定时器
    if (tip_timer) {
        lv_timer_del(tip_timer);
        tip_timer = NULL;
        printf("DEBUG: Timer deleted\n");
    }
    
    // 2. 处理待定操作
    lv_timer_handler();
    usleep(10000);
    lv_timer_handler();
    
    // 3. 删除屏幕（会自动删除所有子对象）
    if (gif_screen) {
        printf("DEBUG: Deleting screen object...\n");
        lv_obj_del(gif_screen);
        printf("DEBUG: Screen object deleted\n");
        gif_screen = NULL;
    }
    
    // 4. 重置指针
    gif_obj = NULL;
    tip_label = NULL;
    
    printf("=== REAL GIF Screen Removal Completed ===\n");
}