#include "boot_screen.h"
#include "../common/ui_common.h"
#include "../assets/images/images.h"
#include "../ui.h"

static lv_obj_t * boot_screen = NULL;
static lv_obj_t * progress_bar = NULL;
static lv_obj_t * loading_label = NULL;
static lv_obj_t * loading_icon_obj = NULL;
static lv_obj_t * subtitle_label = NULL;
static lv_obj_t * percent_label = NULL;  // 添加百分比标签变量
static lv_timer_t * progress_timer = NULL;
static lv_timer_t * rotate_timer = NULL;

static int progress_value = 0;
static int rotate_angle = 0;

// 旋转动画回调
static void rotate_timer_cb(lv_timer_t * timer)
{
    if (!loading_icon_obj) {
        lv_timer_del(timer);
        return;
    }
    
    rotate_angle += 10;  // 稍微减慢旋转速度
    
    
    lv_img_set_angle(loading_icon_obj, rotate_angle);
}

// 进度条更新定时器回调
static void progress_timer_cb(lv_timer_t * timer)
{
    if (!boot_screen) {
        lv_timer_del(timer);
        return;
    }
    
    // 调整进度增加速度，使总时间约为3.5秒
    progress_value += 1;  
    
    if (progress_value > 100) {
        progress_value = 100;
        lv_timer_del(progress_timer);
        progress_timer = NULL;
        
        // 停止旋转动画
        if (rotate_timer) {
            lv_timer_del(rotate_timer);
            rotate_timer = NULL;
        }
        
        printf("Boot screen completed, switching to login screen...\n");
        // 切换到登录屏幕
        ui_switch_screen(SCREEN_LOGIN);
        return;
    }
    
    lv_bar_set_value(progress_bar, progress_value, LV_ANIM_ON);
    
    // 更新百分比显示
    if (percent_label) {
        char percent_text[10];
        snprintf(percent_text, sizeof(percent_text), "%d%%", progress_value);
        lv_label_set_text(percent_label, percent_text);
    }
}

void boot_screen_create(void)
{
    printf("Creating boot screen...\n");
    
    // 重置状态
    progress_value = 0;
    rotate_angle = 0;
    
    // 创建启动屏幕
    boot_screen = lv_obj_create(NULL);
    if (!boot_screen) {
        printf("Failed to create boot screen object!\n");
        return;
    }
    
    lv_obj_set_size(boot_screen, 800, 480);
    lv_obj_clear_flag(boot_screen, LV_OBJ_FLAG_SCROLLABLE);
    
    /* 背景 ─ 深灰金属渐变 */
    static lv_style_t bg_style;
    lv_style_init(&bg_style);
    lv_style_set_bg_color(&bg_style, lv_color_hex(0x0E0F13));
    lv_style_set_bg_grad_color(&bg_style, lv_color_hex(0x1C1E24));
    lv_style_set_bg_grad_dir(&bg_style, LV_GRAD_DIR_VER);
    lv_style_set_bg_opa(&bg_style, LV_OPA_COVER);
    lv_obj_add_style(boot_screen, &bg_style, LV_PART_MAIN);

    /* 顶部轻金属高光线 */
    lv_obj_t * top_line = lv_obj_create(boot_screen);
    lv_obj_set_size(top_line, 800, 2);
    lv_obj_align(top_line, LV_ALIGN_TOP_MID, 0, 0);
    lv_obj_set_style_bg_color(top_line, lv_color_hex(0xDADADA), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(top_line, LV_OPA_40, LV_PART_MAIN);
    lv_obj_set_style_border_width(top_line, 0, LV_PART_MAIN);

    /* ========== 图标玻璃容器 ========== */
    lv_obj_t * icon_container = lv_obj_create(boot_screen);
    lv_obj_set_size(icon_container, 200, 200);
    lv_obj_align(icon_container, LV_ALIGN_CENTER, 0, -90);

    static lv_style_t icon_style;
    lv_style_init(&icon_style);
    lv_style_set_bg_color(&icon_style, lv_color_hex(0xFFFFFF));
    lv_style_set_bg_grad_color(&icon_style, lv_color_hex(0xE0E0E0));
    lv_style_set_bg_grad_dir(&icon_style, LV_GRAD_DIR_VER);
    lv_style_set_bg_opa(&icon_style, LV_OPA_20);     
    lv_style_set_radius(&icon_style, 100);
    lv_style_set_border_color(&icon_style, lv_color_hex(0x888888));
    lv_style_set_border_opa(&icon_style, LV_OPA_30);
    lv_style_set_border_width(&icon_style, 2);

    /* 轻柔光阴影 */
    lv_style_set_shadow_color(&icon_style, lv_color_hex(0x000000));
    lv_style_set_shadow_opa(&icon_style, LV_OPA_40);
    lv_style_set_shadow_width(&icon_style, 36);
    lv_style_set_shadow_spread(&icon_style, 4);
    lv_style_set_shadow_ofs_y(&icon_style, 10);

    lv_obj_add_style(icon_container, &icon_style, LV_PART_MAIN);

    /* 图标 */
    loading_icon_obj = lv_img_create(icon_container);
    lv_img_set_src(loading_icon_obj, &loading_icon);
    lv_obj_align(loading_icon_obj, LV_ALIGN_CENTER, 0, 0);
    lv_obj_set_style_transform_zoom(loading_icon_obj, 216, LV_PART_MAIN);


    /* ========== 标题 ========== */
    lv_obj_t * title_label = lv_label_create(boot_screen);
    lv_label_set_text(title_label, "Xiaomi Automobile");
    lv_obj_set_style_text_color(title_label, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_font(title_label, &lv_font_montserrat_28, LV_PART_MAIN);
    lv_obj_align_to(title_label, icon_container, LV_ALIGN_OUT_BOTTOM_MID, 0, 25);


    /* ========== 副标题 ========== */
    subtitle_label = lv_label_create(boot_screen);
    lv_label_set_text(subtitle_label, "System Booting...");
    lv_obj_set_style_text_color(subtitle_label, lv_color_hex(0xA8A8A8), LV_PART_MAIN);
    lv_obj_set_style_text_font(subtitle_label, &lv_font_montserrat_16, LV_PART_MAIN);
    lv_obj_set_style_text_opa(subtitle_label, LV_OPA_90, LV_PART_MAIN);
    lv_obj_align_to(subtitle_label, title_label, LV_ALIGN_OUT_BOTTOM_MID, 0, 10);


    /* ========== 进度条容器 ========== */
    lv_obj_t * progress_container = lv_obj_create(boot_screen);
    lv_obj_set_size(progress_container, 600, 120);
    lv_obj_align(progress_container, LV_ALIGN_CENTER, 0, 150);
    lv_obj_set_style_bg_opa(progress_container, LV_OPA_0, LV_PART_MAIN);
    lv_obj_set_style_border_width(progress_container, 0, LV_PART_MAIN);


    /* 状态文字（更高级的灰色） */
    loading_label = lv_label_create(progress_container);
    lv_label_set_text(loading_label, "Initializing System Modules");
    lv_obj_set_style_text_color(loading_label, lv_color_hex(0xD0D0D0), LV_PART_MAIN);
    lv_obj_set_style_text_font(loading_label, &lv_font_montserrat_18, LV_PART_MAIN);
    lv_obj_align(loading_label, LV_ALIGN_TOP_MID, 0, 0);


    /* ========== 豪华金属风进度条 ========== */
    progress_bar = lv_bar_create(progress_container);
    lv_obj_set_size(progress_bar, 560, 10);
    lv_obj_align_to(progress_bar, loading_label, LV_ALIGN_OUT_BOTTOM_MID, 0, 15);
    lv_bar_set_value(progress_bar, 0, LV_ANIM_OFF);

    /* 背景条（金属灰） */
    lv_obj_set_style_bg_color(progress_bar, lv_color_hex(0x3A3A3A), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(progress_bar, LV_OPA_70, LV_PART_MAIN);
    lv_obj_set_style_radius(progress_bar, 5, LV_PART_MAIN);

    /* 指示器：真正的豪车渐变光带 */
    lv_obj_set_style_bg_color(progress_bar, lv_color_hex(0xFF9A2A), LV_PART_INDICATOR);
    lv_obj_set_style_bg_grad_color(progress_bar, lv_color_hex(0xFFD27E), LV_PART_INDICATOR);
    lv_obj_set_style_bg_grad_dir(progress_bar, LV_GRAD_DIR_HOR, LV_PART_INDICATOR);
    lv_obj_set_style_radius(progress_bar, 5, LV_PART_INDICATOR);

    /* 金色辉光 */
    lv_obj_set_style_shadow_color(progress_bar, lv_color_hex(0xFF8A00), LV_PART_INDICATOR);
    lv_obj_set_style_shadow_opa(progress_bar, LV_OPA_20, LV_PART_INDICATOR);
    lv_obj_set_style_shadow_width(progress_bar, 22, LV_PART_INDICATOR);
    lv_obj_set_style_shadow_spread(progress_bar, 2, LV_PART_INDICATOR);


    /* 百分比数字（不重叠，居中放置） */
    percent_label = lv_label_create(progress_container);
    lv_label_set_text(percent_label, "0%");
    lv_obj_set_style_text_color(percent_label, lv_color_hex(0xFFC278), LV_PART_MAIN);
    lv_obj_set_style_text_font(percent_label, &lv_font_montserrat_18, LV_PART_MAIN);
    lv_obj_align_to(percent_label, progress_bar, LV_ALIGN_OUT_BOTTOM_MID, 0, 12);


    /* ========== 底部版权（轻灰色） ========== */
    lv_obj_t * copyright_label = lv_label_create(boot_screen);
    lv_label_set_text(copyright_label, "Xiaomi Automobile | Exploring Future Mobility");
    lv_obj_set_style_text_color(copyright_label, lv_color_hex(0x707070), LV_PART_MAIN);
    lv_obj_set_style_text_font(copyright_label, &lv_font_montserrat_12, LV_PART_MAIN);
    lv_obj_align(copyright_label, LV_ALIGN_BOTTOM_MID, 0, -15);
    
    // 创建进度更新定时器 - 调整为35ms使总时间约为3.5秒
    progress_timer = lv_timer_create(progress_timer_cb, 35, NULL);
    
    // 创建旋转动画定时器
    rotate_timer = lv_timer_create(rotate_timer_cb, 35, NULL);
    
    // 加载屏幕
    lv_scr_load(boot_screen);
    
    printf("Boot screen created successfully.\n");
}

void boot_screen_update_progress(int value)
{
    if (progress_bar) {
        lv_bar_set_value(progress_bar, value, LV_ANIM_ON);
        
        // 更新百分比显示
        if (percent_label) {
            char percent_text[10];
            snprintf(percent_text, sizeof(percent_text), "%d%%", value);
            lv_label_set_text(percent_label, percent_text);
        }
    }
}

void boot_screen_remove(void)
{
    printf("Removing boot screen...\n");
    
    if (progress_timer) {
        lv_timer_del(progress_timer);
        progress_timer = NULL;
    }
    
    if (rotate_timer) {
        lv_timer_del(rotate_timer);
        rotate_timer = NULL;
    }
    
    if (boot_screen) {
        lv_obj_del(boot_screen);
        boot_screen = NULL;
        progress_bar = NULL;
        loading_label = NULL;
        loading_icon_obj = NULL;
        subtitle_label = NULL;
        percent_label = NULL;
    }
    
    printf("Boot screen removed.\n");
}