// screens/car_info_screen.c
#include "car_info_screen.h"
#include "../common/ui_common.h"
#include "../ui.h"
#include <stdio.h>
#include <string.h>
#include <time.h>
#include <math.h>

// 直接包含图片C文件的声明
extern const lv_img_dsc_t su7_display1;
extern const lv_img_dsc_t su7_display2;
extern const lv_img_dsc_t su7_display3;
extern const lv_img_dsc_t yu7_display1;
extern const lv_img_dsc_t yu7_display2;
extern const lv_img_dsc_t yu7_display3;
extern const lv_img_dsc_t su7_front;
extern const lv_img_dsc_t su7_side;
extern const lv_img_dsc_t yu7_front;
extern const lv_img_dsc_t yu7_side;
// 字体声明
extern const lv_font_t simfang_16;
extern const lv_font_t simfang_20;

static lv_timer_t * simple_clock_timer = NULL;

// 从官方 example 复制的时钟资源 */
extern const lv_img_dsc_t img_clock_face;
extern const lv_img_dsc_t img_clock_hour;
extern const lv_img_dsc_t img_clock_min;
extern const lv_img_dsc_t img_clock_sec;

static lv_obj_t * car_info_screen = NULL;
static lv_obj_t * car_image = NULL;
static lv_obj_t * car_model_label = NULL;
static lv_obj_t * specs_container = NULL;
static lv_obj_t * img_container = NULL;
static lv_obj_t * image_indicator = NULL;


static const char* current_model = "SU7";
static int current_image_index = 0;
static int total_images = 5;

/* 声明官方时钟 demo 的函数 */
// void lv_example_clock_1(void);

// 图片资源数组
static const lv_img_dsc_t* su7_images[] = {
    &su7_display1,
    &su7_display2,
    &su7_display3,
    &su7_front,  
    &su7_side    

};

// YU7图片资源数组
static const lv_img_dsc_t* yu7_images[] = {
    &yu7_display1,
    &yu7_display2,
    &yu7_display3,
    &yu7_front,  
    &yu7_side    
};

// 规格标题和内容
static const char* su7_specs_titles[] = {
    "表现",
    "续航与充电",
    "尺寸",
    "特点"
};
// SU7规格内容
static const char* su7_specs_content[] = {
    "0-100km/h: 3.1s\nTop Speed: 265km/h\nPower: 495 kW",
    "Range: 800 km\n800V Platform\n15min for 500km",
    "Length: 4995mm\nWidth: 1963mm\nHeight: 1455mm",
    "Xiaomi HyperOS\nL2+ Autonomous Driving\nPremium Sound System"
};
// YU7规格标题和内容
static const char* yu7_specs_titles[] = {
    "表现",
    "续航与充电",
    "尺寸",
    "特点"
};
// YU7规格内容
static const char* yu7_specs_content[] = {
    "0-100km/h: 3.2s\nTop Speed: 250km/h\nPower: 420 kW",
    "Range: 750 km\nKirin Battery\n10min for 400km",
    "Length: 5118mm\nWidth: 1987mm\nHeight: 1756mm",
    "Xiaomi HyperOS\nL3 Autonomous Driving\nExecutive Interior"
};

// 时钟定时器回调函数
/*小型模拟时钟的指针刷新*/
static void simple_clock_timer_cb(lv_timer_t * t)
{
    if(!t || !t->user_data) return;

    lv_obj_t ** hands = (lv_obj_t **)t->user_data;

    lv_obj_t * hour_hand = hands[0];
    lv_obj_t * min_hand  = hands[1];
    lv_obj_t * sec_hand  = hands[2];

    if(!hour_hand || !min_hand || !sec_hand) {
        return;
    }

    /* 当前系统时间 */
    time_t now = time(NULL);
    struct tm tm_info;
    localtime_r(&now, &tm_info);

    int hh = tm_info.tm_hour % 12;
    int mm = tm_info.tm_min;
    int ss = tm_info.tm_sec;

    double ang_s = ss * 6.0;
    double ang_m = mm * 6.0 + ss * 0.1;
    double ang_h = hh * 30.0 + mm * 0.5;

    double rad_s = (ang_s - 90.0) * M_PI / 180.0;
    double rad_m = (ang_m - 90.0) * M_PI / 180.0;
    double rad_h = (ang_h - 90.0) * M_PI / 180.0;

    const int C = 30;       /* line 对象中心 */
    const int L_sec  = 26;
    const int L_min  = 22;
    const int L_hour = 16;

    /* 秒针 */
    lv_point_t sec_pts[2];
    sec_pts[0].x = C;
    sec_pts[0].y = C;
    sec_pts[1].x = C + (int)(cos(rad_s) * L_sec);
    sec_pts[1].y = C + (int)(sin(rad_s) * L_sec);
    lv_line_set_points(sec_hand, sec_pts, 2);

    /* 分针 */
    lv_point_t min_pts[2];
    min_pts[0].x = C;
    min_pts[0].y = C;
    min_pts[1].x = C + (int)(cos(rad_m) * L_min);
    min_pts[1].y = C + (int)(sin(rad_m) * L_min);
    lv_line_set_points(min_hand, min_pts, 2);

    /* 时针 */
    lv_point_t hour_pts[2];
    hour_pts[0].x = C;
    hour_pts[0].y = C;
    hour_pts[1].x = C + (int)(cos(rad_h) * L_hour);
    hour_pts[1].y = C + (int)(sin(rad_h) * L_hour);
    lv_line_set_points(hour_hand, hour_pts, 2);

    lv_obj_invalidate(sec_hand);
    lv_obj_invalidate(min_hand);
    lv_obj_invalidate(hour_hand);
}

// 返回按钮事件回调
static void return_btn_event_cb(lv_event_t * e)
{
    lv_event_code_t code = lv_event_get_code(e);
    if(code == LV_EVENT_CLICKED) {
        printf("Return button clicked\n");
        ui_switch_screen(SCREEN_CAR_SELECT);
    }
}
// 更新图像指示器文本
static void update_image_indicator(void)
{
    if (image_indicator) {
        char indicator[20];
        snprintf(indicator, sizeof(indicator), "%d/%d", current_image_index + 1, total_images);
        lv_label_set_text(image_indicator, indicator);
    }
}
// 强制刷新屏幕以更新图像显示
static void force_framebuffer_refresh(void)
{
    if (!car_image || !img_container) return;
    
    lv_obj_invalidate(car_image);
    lv_obj_invalidate(img_container);
    lv_obj_invalidate(lv_scr_act());
    lv_refr_now(NULL);
}
// 切换汽车图片的函数
static void switch_car_image_fb(int new_index)
{
    if (!car_image) {
        printf("Error: car_image is NULL\n");
        return;
    }
    
    const lv_img_dsc_t** images;
    int image_count;
    
    if(strcmp(current_model, "SU7") == 0) {
        images = su7_images;
        image_count = sizeof(su7_images) / sizeof(su7_images[0]);
    } else {
        images = yu7_images;
        image_count = sizeof(yu7_images) / sizeof(yu7_images[0]);
    }
    
    if (new_index < 0) new_index = image_count - 1;
    if (new_index >= image_count) new_index = 0;
    
    current_image_index = new_index;
    
    const lv_img_dsc_t* new_image = images[current_image_index];
    printf("Switching to image: model=%s, index=%d\n", current_model, current_image_index);
    
    lv_img_set_src(car_image, new_image);
    update_image_indicator();
    force_framebuffer_refresh();
    
    printf("Image switched successfully\n");
}
// 上一张图片按钮事件回调
static void prev_btn_event_cb(lv_event_t * e)
{
    lv_event_code_t code = lv_event_get_code(e);
    if(code == LV_EVENT_CLICKED) {
        printf("Previous image button clicked\n");
        switch_car_image_fb(current_image_index - 1);
    }
}

static void next_btn_event_cb(lv_event_t * e)
{
    lv_event_code_t code = lv_event_get_code(e);
    if(code == LV_EVENT_CLICKED) {
        printf("Next image button clicked\n");
        switch_car_image_fb(current_image_index + 1);
    }
}
// 创建单个规格卡片的函数
static void create_specs_card(lv_obj_t * parent, const char* title, const char* content, int index)
{
    // 创建规格卡片
    lv_obj_t * card = lv_obj_create(parent);
    lv_obj_set_size(card, 260, 80);
    lv_obj_set_style_bg_color(card, lv_color_hex(0x252525), LV_PART_MAIN);
    lv_obj_set_style_bg_grad_color(card, lv_color_hex(0x1a1a1a), LV_PART_MAIN);
    lv_obj_set_style_bg_grad_dir(card, LV_GRAD_DIR_VER, LV_PART_MAIN);
    lv_obj_set_style_radius(card, 12, LV_PART_MAIN);
    lv_obj_set_style_shadow_color(card, lv_color_hex(0x000000), LV_PART_MAIN);
    lv_obj_set_style_shadow_opa(card, LV_OPA_50, LV_PART_MAIN);
    lv_obj_set_style_shadow_width(card, 15, LV_PART_MAIN);
    lv_obj_set_style_shadow_spread(card, 3, LV_PART_MAIN);
    lv_obj_set_style_border_width(card, 1, LV_PART_MAIN);
    lv_obj_set_style_border_color(card, lv_color_hex(0x404040), LV_PART_MAIN);
    
    // 卡片标题
    lv_obj_t * title_label = lv_label_create(card);
    lv_label_set_text(title_label, title);
    lv_obj_set_style_text_color(title_label, PRIMARY_COLOR, LV_PART_MAIN);
    lv_obj_set_style_text_font(title_label, &simfang_16, LV_PART_MAIN);
    lv_obj_align(title_label, LV_ALIGN_TOP_LEFT, 15, 10);
    
    // 卡片内容
    lv_obj_t * content_label = lv_label_create(card);
    lv_label_set_text(content_label, content);
    lv_obj_set_style_text_color(content_label, SECONDARY_TEXT_COLOR, LV_PART_MAIN);
    lv_obj_set_style_text_font(content_label, &lv_font_montserrat_12, LV_PART_MAIN);
    lv_obj_align(content_label, LV_ALIGN_TOP_LEFT, 15, 35);
    
    // 位置调整
    lv_obj_align(card, LV_ALIGN_TOP_LEFT, 10, 60 + index * 90);
}
// 更新规格显示内容
static void update_specs_display(void)
{
    if (!specs_container) {
        printf("Error: specs_container is NULL\n");
        return;
    }
    
    // 清除旧的规格信息
    lv_obj_clean(specs_container);
    
    // 添加规格标题
    lv_obj_t * specs_title = lv_label_create(specs_container);
    lv_label_set_text(specs_title, "规格");
    lv_obj_set_style_text_color(specs_title, TEXT_COLOR, LV_PART_MAIN);
    lv_obj_set_style_text_font(specs_title, &simfang_20, LV_PART_MAIN);
    lv_obj_align(specs_title, LV_ALIGN_TOP_MID, 0, 20);
    
    // 添加规格卡片
    const char** titles;
    const char** content;
    
    if(strcmp(current_model, "SU7") == 0) {
        titles = su7_specs_titles;
        content = su7_specs_content;
    } else {
        titles = yu7_specs_titles;
        content = yu7_specs_content;
    }
    
    int specs_count = sizeof(su7_specs_titles) / sizeof(su7_specs_titles[0]);
    for(int i = 0; i < specs_count; i++) {
        create_specs_card(specs_container, titles[i], content[i], i);
    }
}
// 创建车型信息屏幕的函数
void car_info_screen_create(void)
{
    printf("Creating car info screen...\n");
    
    // 创建车型信息屏幕
    car_info_screen = lv_obj_create(NULL);
    if (!car_info_screen) {
        printf("Failed to create car info screen!\n");
        return;
    }
    
    lv_obj_set_size(car_info_screen, 800, 480);
    
    // 创建高级渐变背景
    static lv_style_t bg_style;
    lv_style_init(&bg_style);
    lv_style_set_bg_color(&bg_style, lv_color_hex(0x0a0a0a));
    lv_style_set_bg_grad_color(&bg_style, lv_color_hex(0x1a1a1a));
    lv_style_set_bg_grad_dir(&bg_style, LV_GRAD_DIR_VER);
    lv_style_set_bg_opa(&bg_style, LV_OPA_COVER);
    
    lv_obj_add_style(car_info_screen, &bg_style, LV_PART_MAIN);
    lv_obj_clear_flag(car_info_screen, LV_OBJ_FLAG_SCROLLABLE);
    
    // 创建顶部装饰条
    // lv_obj_t * top_bar = lv_obj_create(car_info_screen);
    // lv_obj_set_size(top_bar, 800, 4);
    // lv_obj_set_style_bg_color(top_bar, PRIMARY_COLOR, LV_PART_MAIN);
    // lv_obj_set_style_bg_grad_color(top_bar, lv_color_lighten(PRIMARY_COLOR, 50), LV_PART_MAIN);
    // lv_obj_set_style_bg_grad_dir(top_bar, LV_GRAD_DIR_HOR, LV_PART_MAIN);
    // lv_obj_set_style_border_width(top_bar, 0, LV_PART_MAIN);
    // lv_obj_align(top_bar, LV_ALIGN_TOP_MID, 0, 0);
    
    // 创建返回按钮
    lv_obj_t * return_btn = lv_btn_create(car_info_screen);
    lv_obj_set_size(return_btn, 120, 40);
    lv_obj_align(return_btn, LV_ALIGN_TOP_LEFT, 30, 20);
    lv_obj_set_style_bg_color(return_btn, lv_color_hex(0x252525), LV_PART_MAIN);
    lv_obj_set_style_bg_grad_color(return_btn, lv_color_hex(0x1a1a1a), LV_PART_MAIN);
    lv_obj_set_style_bg_grad_dir(return_btn, LV_GRAD_DIR_VER, LV_PART_MAIN);
    lv_obj_set_style_radius(return_btn, 8, LV_PART_MAIN);
    lv_obj_set_style_shadow_color(return_btn, lv_color_hex(0x000000), LV_PART_MAIN);
    lv_obj_set_style_shadow_opa(return_btn, LV_OPA_30, LV_PART_MAIN);
    lv_obj_set_style_shadow_width(return_btn, 10, LV_PART_MAIN);
    lv_obj_add_event_cb(return_btn, return_btn_event_cb, LV_EVENT_CLICKED, NULL);
    
    lv_obj_t * return_label = lv_label_create(return_btn);
    lv_label_set_text(return_label, "< BACK");
    lv_obj_set_style_text_color(return_label, TEXT_COLOR, LV_PART_MAIN);
    lv_obj_set_style_text_font(return_label, &lv_font_montserrat_16, LV_PART_MAIN);
    lv_obj_center(return_label);
    
    // 创建车型标题
    car_model_label = lv_label_create(car_info_screen);
    char title[50];
    snprintf(title, sizeof(title), "XIAOMI %s", current_model);  // 动态生成标题
    lv_label_set_text(car_model_label, title);
    lv_obj_set_style_text_color(car_model_label, TEXT_COLOR, LV_PART_MAIN);
    lv_obj_set_style_text_font(car_model_label, &lv_font_montserrat_32, LV_PART_MAIN);
    lv_obj_set_style_text_opa(car_model_label, LV_OPA_90, LV_PART_MAIN);
    lv_obj_align(car_model_label, LV_ALIGN_TOP_MID, 0, 25);

    //创建小时钟区域,放在右上角(调用官方demo时钟)
    /*========================================
     * 小尺寸时钟（右上角）
     *=======================================*/

    lv_obj_t * clock_cont = lv_obj_create(car_info_screen);
    lv_obj_set_size(clock_cont, 70, 70);
    lv_obj_set_style_bg_opa(clock_cont, LV_OPA_TRANSP, 0);
    lv_obj_set_style_border_opa(clock_cont, LV_OPA_TRANSP, 0);
    lv_obj_align(clock_cont, LV_ALIGN_TOP_RIGHT, -20, 5);

    /* 表盘 */
    lv_obj_t * dial = lv_obj_create(clock_cont);
    lv_obj_set_size(dial, 60, 60);
    lv_obj_center(dial);
    lv_obj_set_style_radius(dial, LV_RADIUS_CIRCLE, 0);
    lv_obj_set_style_bg_opa(dial, LV_OPA_TRANSP, 0);
    lv_obj_set_style_border_width(dial, 3, 0);
    lv_obj_set_style_border_color(dial, lv_color_hex(0xFFFFFF), 0);

    /* 表盘光晕效果 */
    lv_obj_set_style_shadow_width(dial, 12, 0);
    lv_obj_set_style_shadow_color(dial, lv_color_hex(0x00A8FF), 0);
    lv_obj_set_style_shadow_spread(dial, 2, 0);

    /* 中心点 */
    lv_obj_t * center_dot = lv_obj_create(clock_cont);
    lv_obj_set_size(center_dot, 6, 6);
    lv_obj_center(center_dot);
    lv_obj_set_style_radius(center_dot, LV_RADIUS_CIRCLE, 0);
    lv_obj_set_style_bg_color(center_dot, lv_color_hex(0xFFFFFF), 0);
    lv_obj_set_style_bg_opa(center_dot, LV_OPA_COVER, 0);

    /* 常量 */
    const int C = 30;
    const int L_SEC  = 26;
    const int L_MIN  = 22;
    const int L_HOUR = 16;

    /* ----------- 刻度（12 大刻度 + 60 小刻度） ----------- */

    for(int i = 0; i < 60; i++)
    {
        double angle = (i * 6 - 90) * M_PI / 180.0;

        int R = 28;
        int x_start, y_start, x_end, y_end;

        if(i % 5 == 0) {
            /* 大刻度 */
            x_start = C + cos(angle) * (R - 6);
            y_start = C + sin(angle) * (R - 6);
            x_end   = C + cos(angle) * R;
            y_end   = C + sin(angle) * R;
        } else {
            /* 小刻度 */
            x_start = C + cos(angle) * (R - 3);
            y_start = C + sin(angle) * (R - 3);
            x_end   = C + cos(angle) * R;
            y_end   = C + sin(angle) * R;
        }

        lv_obj_t * tick = lv_line_create(clock_cont);
        lv_obj_set_size(tick, 60, 60);

        lv_point_t pts[2] = {{x_start, y_start}, {x_end, y_end}};
        lv_line_set_points(tick, pts, 2);

        if(i % 5 == 0) {
            lv_obj_set_style_line_width(tick, 2, 0);
            lv_obj_set_style_line_color(tick, lv_color_hex(0xFFFFFF), 0);
        } else {
            lv_obj_set_style_line_width(tick, 1, 0);
            lv_obj_set_style_line_color(tick, lv_color_hex(0xAAAAAA), 0);
        }

        lv_obj_center(tick);
    }

    /* ----------- 时针 ----------- */
    lv_obj_t * hour_hand = lv_line_create(clock_cont);
    lv_obj_set_size(hour_hand, 60, 60);
    lv_point_t hour_init[2] = {{C, C}, {C, C - L_HOUR}};
    lv_line_set_points(hour_hand, hour_init, 2);
    lv_obj_set_style_line_width(hour_hand, 4, 0);
    lv_obj_set_style_line_color(hour_hand, lv_color_hex(0xFFFFFF), 0);
    lv_obj_center(hour_hand);

    /* 指针夜光 */
    lv_obj_set_style_shadow_width(hour_hand, 8, 0);
    lv_obj_set_style_shadow_color(hour_hand, lv_color_hex(0x00FFFF), 0);

    /* ----------- 分针 ----------- */
    lv_obj_t * min_hand = lv_line_create(clock_cont);
    lv_obj_set_size(min_hand, 60, 60);
    lv_point_t min_init[2] = {{C, C}, {C, C - L_MIN}};
    lv_line_set_points(min_hand, min_init, 2);
    lv_obj_set_style_line_width(min_hand, 3, 0);
    lv_obj_set_style_line_color(min_hand, lv_color_hex(0xFFFFFF), 0);
    lv_obj_center(min_hand);

    lv_obj_set_style_shadow_width(min_hand, 8, 0);
    lv_obj_set_style_shadow_color(min_hand, lv_color_hex(0x00FFFF), 0);

    /* ----------- 秒针 ----------- */
    lv_obj_t * sec_hand = lv_line_create(clock_cont);
    lv_obj_set_size(sec_hand, 60, 60);
    lv_point_t sec_init[2] = {{C, C}, {C, C - L_SEC}};
    lv_line_set_points(sec_hand, sec_init, 2);
    lv_obj_set_style_line_width(sec_hand, 2, 0);
    lv_obj_set_style_line_color(sec_hand, lv_color_hex(0xFF3333), 0);
    lv_obj_center(sec_hand);

    lv_obj_set_style_shadow_width(sec_hand, 6, 0);
    lv_obj_set_style_shadow_color(sec_hand, lv_color_hex(0xFF6666), 0);

    /* ----------- 绑定手表指针到数组，供 timer 使用 ----------- */
    static lv_obj_t * hands[3];
    hands[0] = hour_hand;
    hands[1] = min_hand;
    hands[2] = sec_hand;

    /* ----------- 启动定时器，每 500ms 刷新一次 ----------- */
simple_clock_timer = lv_timer_create(simple_clock_timer_cb, 500, hands);

    /* 缩放（可选） */
    lv_obj_set_style_transform_zoom(clock_cont, 80, 0);



    // 创建车辆图片显示区域
    img_container = lv_obj_create(car_info_screen);
    lv_obj_set_size(img_container, 420, 270);
    lv_obj_align(img_container, LV_ALIGN_TOP_LEFT, 30, 90);
    lv_obj_set_style_bg_color(img_container, lv_color_hex(0x1a1a1a), LV_PART_MAIN);
    lv_obj_set_style_bg_grad_color(img_container, lv_color_hex(0x252525), LV_PART_MAIN);
    lv_obj_set_style_bg_grad_dir(img_container, LV_GRAD_DIR_VER, LV_PART_MAIN);
    lv_obj_set_style_radius(img_container, 16, LV_PART_MAIN);
    lv_obj_set_style_shadow_color(img_container, lv_color_hex(0x000000), LV_PART_MAIN);
    lv_obj_set_style_shadow_opa(img_container, LV_OPA_50, LV_PART_MAIN);
    lv_obj_set_style_shadow_width(img_container, 25, LV_PART_MAIN);
    lv_obj_set_style_shadow_spread(img_container, 5, LV_PART_MAIN);
    lv_obj_set_style_border_width(img_container, 2, LV_PART_MAIN);
    lv_obj_set_style_border_color(img_container, lv_color_hex(0x404040), LV_PART_MAIN);
    
    // 创建车辆图片
    car_image = lv_img_create(img_container);
    
    // 设置初始图片
    const lv_img_dsc_t* initial_image;
    if(strcmp(current_model, "SU7") == 0) {
        initial_image = &su7_display1;
    } else {
        initial_image = &yu7_display1;
    }
    
    printf("Setting initial image\n");
    lv_img_set_src(car_image, initial_image);
    lv_obj_align(car_image, LV_ALIGN_CENTER, 0, 0);
    
    // 创建图片控制区域
    lv_obj_t * control_container = lv_obj_create(car_info_screen);
    lv_obj_set_size(control_container, 420, 60);
    lv_obj_align_to(control_container, img_container, LV_ALIGN_OUT_BOTTOM_MID, 0, 15);
    lv_obj_set_style_bg_opa(control_container, LV_OPA_0, LV_PART_MAIN);
    lv_obj_set_style_border_width(control_container, 0, LV_PART_MAIN);
    
    // 创建上一张按钮
    lv_obj_t * prev_btn = lv_btn_create(control_container);
    lv_obj_set_size(prev_btn, 50, 40);
    lv_obj_align(prev_btn, LV_ALIGN_LEFT_MID, 0, 0);
    lv_obj_set_style_bg_color(prev_btn, lv_color_hex(0xF5F5F5), LV_PART_MAIN);
    lv_obj_set_style_bg_grad_color(prev_btn, lv_color_hex(0x1a1a1a), LV_PART_MAIN);
    lv_obj_set_style_bg_grad_dir(prev_btn, LV_GRAD_DIR_VER, LV_PART_MAIN);
    lv_obj_set_style_radius(prev_btn, 8, LV_PART_MAIN);
    lv_obj_add_event_cb(prev_btn, prev_btn_event_cb, LV_EVENT_CLICKED, NULL);
    
    lv_obj_t * prev_label = lv_label_create(prev_btn);
    lv_label_set_text(prev_label, "<");
    lv_obj_set_style_text_color(prev_label, TEXT_COLOR, LV_PART_MAIN);
    lv_obj_set_style_text_font(prev_label, &lv_font_montserrat_20, LV_PART_MAIN);
    lv_obj_center(prev_label);
    
    // 创建图片指示器
    image_indicator = lv_label_create(control_container);
    update_image_indicator();
    lv_obj_set_style_text_color(image_indicator, SECONDARY_TEXT_COLOR, LV_PART_MAIN);
    lv_obj_set_style_text_font(image_indicator, &lv_font_montserrat_16, LV_PART_MAIN);
    lv_obj_align(image_indicator, LV_ALIGN_CENTER, 0, 0);
    
    // 创建下一张按钮
    lv_obj_t * next_btn = lv_btn_create(control_container);
    lv_obj_set_size(next_btn, 50, 40);
    lv_obj_align(next_btn, LV_ALIGN_RIGHT_MID, 0, 0);
    lv_obj_set_style_bg_color(next_btn, lv_color_hex(0xF5F5F5), LV_PART_MAIN);
    lv_obj_set_style_bg_grad_color(next_btn, lv_color_hex(0x1a1a1a), LV_PART_MAIN);
    lv_obj_set_style_bg_grad_dir(next_btn, LV_GRAD_DIR_VER, LV_PART_MAIN);
    lv_obj_set_style_radius(next_btn, 8, LV_PART_MAIN);
    lv_obj_add_event_cb(next_btn, next_btn_event_cb, LV_EVENT_CLICKED, NULL);
    
    lv_obj_t * next_label = lv_label_create(next_btn);
    lv_label_set_text(next_label, ">");
    lv_obj_set_style_text_color(next_label, TEXT_COLOR, LV_PART_MAIN);
    lv_obj_set_style_text_font(next_label, &lv_font_montserrat_20, LV_PART_MAIN);
    lv_obj_center(next_label);
    
    // 创建配置信息区域
    specs_container = lv_obj_create(car_info_screen);
    lv_obj_set_size(specs_container, 280, 350);
    lv_obj_align(specs_container, LV_ALIGN_TOP_RIGHT, -30, 90);
    lv_obj_set_style_bg_color(specs_container, lv_color_hex(0x1a1a1a), LV_PART_MAIN);
    lv_obj_set_style_bg_grad_color(specs_container, lv_color_hex(0x252525), LV_PART_MAIN);
    lv_obj_set_style_bg_grad_dir(specs_container, LV_GRAD_DIR_VER, LV_PART_MAIN);
    lv_obj_set_style_radius(specs_container, 16, LV_PART_MAIN);
    lv_obj_set_style_shadow_color(specs_container, lv_color_hex(0x000000), LV_PART_MAIN);
    lv_obj_set_style_shadow_opa(specs_container, LV_OPA_50, LV_PART_MAIN);
    lv_obj_set_style_shadow_width(specs_container, 25, LV_PART_MAIN);
    lv_obj_set_style_shadow_spread(specs_container, 5, LV_PART_MAIN);
    lv_obj_set_style_border_width(specs_container, 2, LV_PART_MAIN);
    lv_obj_set_style_border_color(specs_container, lv_color_hex(0x404040), LV_PART_MAIN);
    
    // 初始化配置信息显示
    update_specs_display();
    
    // // 创建底部装饰条
    // lv_obj_t * bottom_decor = lv_obj_create(car_info_screen);
    // lv_obj_set_size(bottom_decor, 600, 2);
    // lv_obj_align(bottom_decor, LV_ALIGN_BOTTOM_MID, 0, -20);
    // lv_obj_set_style_bg_color(bottom_decor, PRIMARY_COLOR, LV_PART_MAIN);
    // lv_obj_set_style_bg_grad_color(bottom_decor, lv_color_lighten(PRIMARY_COLOR, 30), LV_PART_MAIN);
    // lv_obj_set_style_bg_grad_dir(bottom_decor, LV_GRAD_DIR_HOR, LV_PART_MAIN);
    // lv_obj_set_style_border_width(bottom_decor, 0, LV_PART_MAIN);
    
    // 加载屏幕
    lv_scr_load(car_info_screen);
    
    printf("Car info screen created successfully for model: %s\n", current_model);
}
// 设置当前车型的函数
void car_info_screen_set_model(const char* model)
{
    printf("Setting car model to: %s\n", model);
    
    if (!model) {
        printf("Error: model is NULL\n");
        return;
    }
    
    current_model = model;
    current_image_index = 0;
    
    printf("Current model set to: %s, image index reset to 0\n", current_model);
    
    // 更新车型标题
    if (car_model_label) {
        char title[50];
        snprintf(title, sizeof(title), "XIAOMI %s", model);
        lv_label_set_text(car_model_label, title);
        printf("Car model label updated to: %s\n", title);
    } else {
        printf("Warning: car_model_label is NULL\n");
    }
    
    // 更新车辆图片
    if (car_image) {
        const lv_img_dsc_t* image_src = NULL;
        if(strcmp(model, "SU7") == 0) {
            image_src = &su7_display1;
        } else {
            image_src = &yu7_display1;
        }
        
        lv_img_set_src(car_image, image_src);
        update_image_indicator();
        force_framebuffer_refresh();
        printf("Car image source set\n");
    } else {
        printf("Warning: car_image is NULL\n");
    }
    
    // 更新配置信息
    update_specs_display();
    
    printf("Car model set successfully: %s\n", model);
}
// 移除车型信息屏幕的函数
void car_info_screen_remove(void)
{
    printf("Removing car info screen...\n");
    
    if (car_info_screen) {
        lv_obj_del(car_info_screen);
        car_info_screen = NULL;
        car_image = NULL;
        car_model_label = NULL;
        specs_container = NULL;
        img_container = NULL;
        image_indicator = NULL;
    }
    if(simple_clock_timer) {
    lv_timer_del(simple_clock_timer);
    simple_clock_timer = NULL;
    }
    
    printf("Car info screen removed.\n");
}