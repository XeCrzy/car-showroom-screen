// screens/car_select_screen.c
#include "car_select_screen.h"
#include "../common/ui_common.h"
#include "../ui.h"
#include <stdio.h>
#include <string.h>

// 直接包含图片C文件
#include "../assets/images/cars/su7_small.c"
#include "../assets/images/cars/yu7_small.c"

static lv_obj_t * car_select_screen = NULL;
static lv_obj_t * su7_img = NULL;
static lv_obj_t * yu7_img = NULL;
static lv_obj_t * su7_card = NULL;
static lv_obj_t * yu7_card = NULL;

static void su7_btn_event_cb(lv_event_t * e)
{
    lv_event_code_t code = lv_event_get_code(e);
    if(code == LV_EVENT_CLICKED) {
        printf("SU7 button clicked\n");
        
        // 添加点击动画效果
        lv_obj_t * target = lv_event_get_target(e);
        lv_anim_t a;
        lv_anim_init(&a);
        lv_anim_set_var(&a, target);
        lv_anim_set_values(&a, 0, 15);
        lv_anim_set_exec_cb(&a, (lv_anim_exec_xcb_t)lv_obj_set_style_shadow_width);
        lv_anim_set_time(&a, 200);
        lv_anim_set_playback_time(&a, 200);
        lv_anim_start(&a);
        
        ui_set_car_model("SU7");
        ui_switch_screen(SCREEN_CAR_INFO);
    }
}

static void yu7_btn_event_cb(lv_event_t * e)
{
    lv_event_code_t code = lv_event_get_code(e);
    if(code == LV_EVENT_CLICKED) {
        printf("YU7 button clicked\n");
        
        // 添加点击动画效果
        lv_obj_t * target = lv_event_get_target(e);
        lv_anim_t a;
        lv_anim_init(&a);
        lv_anim_set_var(&a, target);
        lv_anim_set_values(&a, 0, 15);
        lv_anim_set_exec_cb(&a, (lv_anim_exec_xcb_t)lv_obj_set_style_shadow_width);
        lv_anim_set_time(&a, 200);
        lv_anim_set_playback_time(&a, 200);
        lv_anim_start(&a);
        
        ui_set_car_model("YU7");
        ui_switch_screen(SCREEN_CAR_INFO);
    }
}

// 淡入动画的回调函数
static void fade_in_anim_cb(void * obj, int32_t opa)
{
    lv_obj_set_style_img_opa(obj, opa, 0);
}

// 水平移动动画的回调函数
static void move_x_anim_cb(void * obj, int32_t x)
{
    lv_obj_set_x(obj, x);
}

// 延迟动画回调 - 启动图片入场动画
static void start_img_anim_cb(lv_anim_t * a)
{
    // YU7从左侧入场 (-400 -> 0)
    lv_anim_t anim_yu7;
    lv_anim_init(&anim_yu7);
    lv_anim_set_var(&anim_yu7, yu7_img);
    lv_anim_set_values(&anim_yu7, -400, 0);
    lv_anim_set_exec_cb(&anim_yu7, move_x_anim_cb);
    lv_anim_set_time(&anim_yu7, 800);
    lv_anim_set_path_cb(&anim_yu7, lv_anim_path_ease_out);
    lv_anim_start(&anim_yu7);
    
    // YU7淡入效果
    lv_anim_t fade_yu7;
    lv_anim_init(&fade_yu7);
    lv_anim_set_var(&fade_yu7, yu7_img);
    lv_anim_set_values(&fade_yu7, 0, LV_OPA_COVER);
    lv_anim_set_exec_cb(&fade_yu7, fade_in_anim_cb);
    lv_anim_set_time(&fade_yu7, 600);
    lv_anim_start(&fade_yu7);
    
    // SU7从右侧入场 (400 -> 0)
    lv_anim_t anim_su7;
    lv_anim_init(&anim_su7);
    lv_anim_set_var(&anim_su7, su7_img);
    lv_anim_set_values(&anim_su7, 400, 0);
    lv_anim_set_exec_cb(&anim_su7, move_x_anim_cb);
    lv_anim_set_time(&anim_su7, 800);
    lv_anim_set_path_cb(&anim_su7, lv_anim_path_ease_out);
    lv_anim_start(&anim_su7);
    
    // SU7淡入效果
    lv_anim_t fade_su7;
    lv_anim_init(&fade_su7);
    lv_anim_set_var(&fade_su7, su7_img);
    lv_anim_set_values(&fade_su7, 0, LV_OPA_COVER);
    lv_anim_set_exec_cb(&fade_su7, fade_in_anim_cb);
    lv_anim_set_time(&fade_su7, 600);
    lv_anim_start(&fade_su7);
}

void car_select_screen_create(void)
{
    printf("Creating car select screen...\n");
    
    // 创建车型选择屏幕
    car_select_screen = lv_obj_create(NULL);
    if (!car_select_screen) {
        printf("Failed to create car select screen!\n");
        return;
    }
    
    lv_obj_set_size(car_select_screen, 800, 480);
    
    // 顶部磨砂玻璃风背景区域
    lv_obj_t * top_decor = lv_obj_create(car_select_screen);
    lv_obj_set_size(top_decor, 800, 140);
    lv_obj_align(top_decor, LV_ALIGN_TOP_MID, 0, 0);
    lv_obj_clear_flag(top_decor, LV_OBJ_FLAG_SCROLLABLE);

    // 半透明玻璃材质
    lv_obj_set_style_bg_color(top_decor, lv_color_hex(0x111111), LV_PART_MAIN);
    lv_obj_set_style_bg_grad_color(top_decor, lv_color_hex(0x1e1e1e), LV_PART_MAIN);
    lv_obj_set_style_bg_grad_dir(top_decor, LV_GRAD_DIR_VER, LV_PART_MAIN);
    lv_obj_set_style_bg_opa(top_decor, LV_OPA_60, LV_PART_MAIN);

    // 玻璃模糊效果（LVGL8 中用强阴影扩散模拟）
    lv_obj_set_style_shadow_color(top_decor, lv_color_hex(0x000000), LV_PART_MAIN);
    lv_obj_set_style_shadow_opa(top_decor, LV_OPA_40, LV_PART_MAIN);
    lv_obj_set_style_shadow_width(top_decor, 35, LV_PART_MAIN);
    lv_obj_set_style_shadow_spread(top_decor, 8, LV_PART_MAIN);
    lv_obj_set_style_shadow_ofs_y(top_decor, 10, LV_PART_MAIN);

    // 高光上沿线条（汽车中控常见视觉元素）
    lv_obj_t * top_glow = lv_obj_create(top_decor);
    lv_obj_set_size(top_glow, 800, 2);
    lv_obj_align(top_glow, LV_ALIGN_TOP_MID, 0, 0);
    lv_obj_set_style_bg_color(top_glow, lv_color_hex(0xaaaaaa), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(top_glow, LV_OPA_40, LV_PART_MAIN);
    lv_obj_set_style_border_width(top_glow, 0, LV_PART_MAIN);

    /* ----- 新标题：更大、更像汽车仪表界面字体排版 ----- */
    lv_obj_t * title_label = lv_label_create(top_decor);
    lv_label_set_text(title_label, "XIAOMI AUTO");
    lv_obj_set_style_text_color(title_label, lv_color_hex(0xffffff), LV_PART_MAIN);
    lv_obj_set_style_text_font(title_label, &lv_font_montserrat_32, LV_PART_MAIN);  
    lv_obj_set_style_text_opa(title_label, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_align(title_label, LV_ALIGN_TOP_MID, 0, 22);

    /* ----- 新副标题：更轻、更优雅的排版 ----- */
    lv_obj_t * subtitle_label = lv_label_create(top_decor);
    lv_label_set_text(subtitle_label, "Future Mobility. Intelligent Drive.");
    lv_obj_set_style_text_color(subtitle_label, lv_color_hex(0xb0b0b0), LV_PART_MAIN);
    lv_obj_set_style_text_font(subtitle_label, &lv_font_montserrat_18, LV_PART_MAIN);
    lv_obj_set_style_text_opa(subtitle_label, LV_OPA_80, LV_PART_MAIN);
    lv_obj_align(subtitle_label, LV_ALIGN_TOP_MID, 0, 70);

    lv_obj_t * prompt_area = lv_obj_create(car_select_screen);
    lv_obj_set_size(prompt_area, 800, 80);
    lv_obj_align(prompt_area, LV_ALIGN_TOP_MID, 0, 160);
    lv_obj_set_style_bg_opa(prompt_area, LV_OPA_0, LV_PART_MAIN);
    lv_obj_clear_flag(prompt_area, LV_OBJ_FLAG_SCROLLABLE);

    // 提示文字（更仪表化，更科技感）
    lv_obj_t * prompt_label = lv_label_create(prompt_area);
    lv_label_set_text(prompt_label, "Select Your Preferred Model");
    lv_obj_set_style_text_color(prompt_label, lv_color_hex(0xffffff), LV_PART_MAIN);
    lv_obj_set_style_text_font(prompt_label, &lv_font_montserrat_24, LV_PART_MAIN);
    lv_obj_set_style_text_letter_space(prompt_label, 1, LV_PART_MAIN);
    lv_obj_align(prompt_label, LV_ALIGN_CENTER, 0, -8);

    // 中心高光线装饰
    lv_obj_t * decor_line = lv_obj_create(prompt_area);
    lv_obj_set_size(decor_line, 240, 3);
    lv_obj_align(decor_line, LV_ALIGN_BOTTOM_MID, 0, -5);

    lv_obj_set_style_bg_color(decor_line, lv_color_hex(0x6dd5ff), LV_PART_MAIN);
    lv_obj_set_style_bg_grad_color(decor_line, lv_color_hex(0xffffff), LV_PART_MAIN);
    lv_obj_set_style_bg_grad_dir(decor_line, LV_GRAD_DIR_HOR, LV_PART_MAIN);
    lv_obj_set_style_bg_opa(decor_line, LV_OPA_70, LV_PART_MAIN);
    lv_obj_set_style_radius(decor_line, 2, LV_PART_MAIN);
    lv_obj_set_style_border_width(decor_line, 0, LV_PART_MAIN);
  
    // 创建车型选择区域
    lv_obj_t * selection_area = lv_obj_create(car_select_screen);
    lv_obj_set_size(selection_area, 800, 240);
    lv_obj_align(selection_area, LV_ALIGN_BOTTOM_MID, 0, -10);
    lv_obj_set_style_bg_opa(selection_area, LV_OPA_0, LV_PART_MAIN);
    lv_obj_set_style_border_width(selection_area, 0, LV_PART_MAIN);
    lv_obj_clear_flag(selection_area, LV_OBJ_FLAG_SCROLLABLE);
    
    // 创建YU7卡片（左侧）- 透明背景
    yu7_card = lv_obj_create(selection_area);
    lv_obj_set_size(yu7_card, 340, 200);
    lv_obj_align(yu7_card, LV_ALIGN_LEFT_MID, 40, 0);
    
    // 设置透明背景
    lv_obj_set_style_bg_opa(yu7_card, LV_OPA_0, LV_PART_MAIN);
    
    // 移除边框
    // lv_obj_set_style_border_width(yu7_card, 1, LV_PART_MAIN);
    // lv_obj_set_style_border_color(yu7_card, lv_color_hex(0x404040), LV_PART_MAIN);
    // lv_obj_set_style_border_opa(yu7_card, LV_OPA_50, LV_PART_MAIN);
    
    // 保留圆角和阴影以保持层次感
    lv_obj_set_style_radius(yu7_card, 16, LV_PART_MAIN);
    lv_obj_set_style_shadow_color(yu7_card, lv_color_hex(0x000000), LV_PART_MAIN);
    lv_obj_set_style_shadow_opa(yu7_card, LV_OPA_60, LV_PART_MAIN);
    lv_obj_set_style_shadow_width(yu7_card, 25, LV_PART_MAIN);
    lv_obj_set_style_shadow_spread(yu7_card, 8, LV_PART_MAIN);
    lv_obj_set_style_shadow_ofs_x(yu7_card, 0, LV_PART_MAIN);
    lv_obj_set_style_shadow_ofs_y(yu7_card, 5, LV_PART_MAIN);
    
    lv_obj_add_event_cb(yu7_card, yu7_btn_event_cb, LV_EVENT_CLICKED, NULL);
    
    // YU7图片 - 修复透明度设置
    yu7_img = lv_img_create(yu7_card);
    lv_img_set_src(yu7_img, &yu7_small);
    lv_obj_set_style_img_opa(yu7_img, 0, LV_PART_MAIN); // 初始透明
    lv_obj_align(yu7_img, LV_ALIGN_CENTER, 0, 10); // 居中显示
    
    // YU7型号文字
    lv_obj_t * yu7_model = lv_label_create(yu7_card);
    lv_label_set_text(yu7_model, "YU7");
    lv_obj_set_style_text_color(yu7_model, TEXT_COLOR, LV_PART_MAIN);
    lv_obj_set_style_text_font(yu7_model, &lv_font_montserrat_24, LV_PART_MAIN);
    lv_obj_align(yu7_model, LV_ALIGN_BOTTOM_MID, 0, -105);
    
    // YU7描述文字
    lv_obj_t * yu7_desc = lv_label_create(yu7_card);
    lv_label_set_text(yu7_desc, "");
    lv_obj_set_style_text_color(yu7_desc, SECONDARY_TEXT_COLOR, LV_PART_MAIN);
    lv_obj_set_style_text_font(yu7_desc, &lv_font_montserrat_14, LV_PART_MAIN);
    lv_obj_align(yu7_desc, LV_ALIGN_BOTTOM_MID, 0, -125);
    
    // 创建SU7卡片（右侧）- 透明背景
    su7_card = lv_obj_create(selection_area);
    lv_obj_set_size(su7_card, 340, 200);
    lv_obj_align(su7_card, LV_ALIGN_RIGHT_MID, -40, 0);
    
    // 设置透明背景
    lv_obj_set_style_bg_opa(su7_card, LV_OPA_0, LV_PART_MAIN);
    
    // 移除边框
    // lv_obj_set_style_border_width(su7_card, 1, LV_PART_MAIN);
    // lv_obj_set_style_border_color(su7_card, lv_color_hex(0x404040), LV_PART_MAIN);
    // lv_obj_set_style_border_opa(su7_card, LV_OPA_50, LV_PART_MAIN);
    
    // 保留圆角和阴影以保持层次感
    lv_obj_set_style_radius(su7_card, 16, LV_PART_MAIN);
    lv_obj_set_style_shadow_color(su7_card, lv_color_hex(0x000000), LV_PART_MAIN);
    lv_obj_set_style_shadow_opa(su7_card, LV_OPA_60, LV_PART_MAIN);
    lv_obj_set_style_shadow_width(su7_card, 25, LV_PART_MAIN);
    lv_obj_set_style_shadow_spread(su7_card, 8, LV_PART_MAIN);
    lv_obj_set_style_shadow_ofs_x(su7_card, 0, LV_PART_MAIN);
    lv_obj_set_style_shadow_ofs_y(su7_card, 5, LV_PART_MAIN);
    
    lv_obj_add_event_cb(su7_card, su7_btn_event_cb, LV_EVENT_CLICKED, NULL);
    
    // SU7图片 - 修复透明度设置
    su7_img = lv_img_create(su7_card);
    lv_img_set_src(su7_img, &su7_small);
    lv_obj_set_style_img_opa(su7_img, 0, LV_PART_MAIN); // 初始透明
    lv_obj_align(su7_img, LV_ALIGN_CENTER, 0, 10); // 居中显示
    
    // SU7型号文字
    lv_obj_t * su7_model = lv_label_create(su7_card);
    lv_label_set_text(su7_model, "SU7");
    lv_obj_set_style_text_color(su7_model, TEXT_COLOR, LV_PART_MAIN);
    lv_obj_set_style_text_font(su7_model, &lv_font_montserrat_24, LV_PART_MAIN);
    lv_obj_align(su7_model, LV_ALIGN_BOTTOM_MID, 0, -105);
    
    // SU7描述文字
    lv_obj_t * su7_desc = lv_label_create(su7_card);
    lv_label_set_text(su7_desc, "");
    lv_obj_set_style_text_color(su7_desc, SECONDARY_TEXT_COLOR, LV_PART_MAIN);
    lv_obj_set_style_text_font(su7_desc, &lv_font_montserrat_14, LV_PART_MAIN);
    lv_obj_align(su7_desc, LV_ALIGN_BOTTOM_MID, 0, -125);
    
    // 加载屏幕
    lv_scr_load(car_select_screen);
    
    // 延迟执行入场动画，确保屏幕已加载
    lv_anim_t delay_anim;
    lv_anim_init(&delay_anim);
    lv_anim_set_var(&delay_anim, NULL);
    lv_anim_set_values(&delay_anim, 0, 1);
    lv_anim_set_exec_cb(&delay_anim, NULL);
    lv_anim_set_time(&delay_anim, 100);
    lv_anim_set_ready_cb(&delay_anim, start_img_anim_cb);
    lv_anim_start(&delay_anim);
    
    printf("Car select screen created successfully.\n");
}

void car_select_screen_remove(void)
{
    printf("Removing car select screen...\n");
    
    if (car_select_screen) {
        lv_obj_del(car_select_screen);
        car_select_screen = NULL;
        su7_img = NULL;
        yu7_img = NULL;
        su7_card = NULL;
        yu7_card = NULL;
    }
    
    printf("Car select screen removed.\n");
}