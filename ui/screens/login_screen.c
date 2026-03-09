#include "login_screen.h"
#include "../ui.h"
#include <stdio.h>
#include <string.h>

static lv_obj_t * login_screen = NULL;
static lv_obj_t * username_ta = NULL;
static lv_obj_t * password_ta = NULL;
static lv_obj_t * error_label = NULL;
static lv_obj_t * kb = NULL;

// Preset credentials
static const char * correct_username = "xie";
static const char * correct_password = "123456";

extern const lv_font_t simfang_24;
extern const lv_font_t simfang_16;

static void login_btn_event_cb(lv_event_t * e)
{
    lv_event_code_t code = lv_event_get_code(e);
    
    if(code == LV_EVENT_CLICKED) {
        // Get username and password
        const char * username = lv_textarea_get_text(username_ta);
        const char * password = lv_textarea_get_text(password_ta);
        
        printf("Login attempt - Username: %s, Password: %s\n", username, password);
        
        // Validate credentials
        if(username != NULL && password != NULL && 
           strcmp(username, correct_username) == 0 && 
           strcmp(password, correct_password) == 0) {
            // Login successful - switch to GIF screen
            printf("Login successful! Switching to GIF screen...\n");
            
            // Hide keyboard first
            if (kb) {
                lv_obj_add_flag(kb, LV_OBJ_FLAG_HIDDEN);
            }
            
            // Small delay to ensure UI cleanup
            usleep(50000);
            
            ui_switch_screen(SCREEN_CAR_SELECT);
        } else {
            // Login failed - show error message
            printf("Login failed! Invalid credentials.\n");
            lv_label_set_text(error_label, "Invalid username or password!");
            lv_obj_clear_flag(error_label, LV_OBJ_FLAG_HIDDEN);
            
            // Clear password field
            lv_textarea_set_text(password_ta, "");
        }
    }
}

static void ta_event_cb(lv_event_t * e)
{
    lv_event_code_t code = lv_event_get_code(e);
    lv_obj_t * ta = lv_event_get_target(e);
    
    if(code == LV_EVENT_CLICKED || code == LV_EVENT_FOCUSED) {
        // Focus on the clicked text area and show keyboard
        if(kb != NULL) {
            lv_keyboard_set_textarea(kb, ta);
            lv_obj_clear_flag(kb, LV_OBJ_FLAG_HIDDEN);
        }
    }
}

static void kb_event_cb(lv_event_t * e)
{
    lv_event_code_t code = lv_event_get_code(e);
    
    if(code == LV_EVENT_READY || code == LV_EVENT_CANCEL) {
        lv_obj_add_flag(kb, LV_OBJ_FLAG_HIDDEN);
    }
}

void login_screen_create(void)
{
    printf("Creating login screen...\n");
    
    // Create login screen
    login_screen = lv_obj_create(NULL);
    lv_obj_set_size(login_screen, 800, 480);
    lv_obj_clear_flag(login_screen, LV_OBJ_FLAG_SCROLLABLE);
    
    // Set background style - dark gradient
    static lv_style_t bg_style;
    lv_style_init(&bg_style);
    lv_style_set_bg_color(&bg_style, lv_color_hex(0x0d1b2a));
    lv_style_set_bg_grad_color(&bg_style, lv_color_hex(0x000000));
    lv_style_set_bg_grad_dir(&bg_style, LV_GRAD_DIR_VER);
    lv_style_set_bg_opa(&bg_style, LV_OPA_COVER);
    lv_obj_add_style(login_screen, &bg_style, LV_PART_MAIN);
    
    // Create header with logo/title
    lv_obj_t * header = lv_obj_create(login_screen);
    lv_obj_set_size(header, 800, 80);
    lv_obj_align(header, LV_ALIGN_TOP_MID, 0, 0);
    lv_obj_set_style_bg_color(header, lv_color_hex(0x1a1f2e), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(header, LV_OPA_80, LV_PART_MAIN);
    lv_obj_set_style_border_width(header, 0, LV_PART_MAIN);
    lv_obj_set_style_radius(header, 0, LV_PART_MAIN);
    
    // Create title in header
    lv_obj_t * title_label = lv_label_create(header);
    lv_label_set_text(title_label, "小米汽车登录界面");
    lv_obj_set_style_text_color(title_label, lv_color_hex(0xffffff), LV_PART_MAIN);
    lv_obj_set_style_text_font(title_label, &simfang_24, LV_PART_MAIN);
    lv_obj_center(title_label);
    
    // Create login container - positioned above keyboard area
    lv_obj_t * login_container = lv_obj_create(login_screen);
    lv_obj_set_size(login_container, 500, 280);
    lv_obj_align(login_container, LV_ALIGN_TOP_MID, 0, 120); // Positioned well above keyboard
    lv_obj_set_style_bg_color(login_container, lv_color_hex(0x1a1f2e), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(login_container, LV_OPA_90, LV_PART_MAIN);
    lv_obj_set_style_border_color(login_container, lv_color_hex(0x2a3f5f), LV_PART_MAIN);
    lv_obj_set_style_border_width(login_container, 2, LV_PART_MAIN);
    lv_obj_set_style_border_opa(login_container, LV_OPA_50, LV_PART_MAIN);
    lv_obj_set_style_radius(login_container, 15, LV_PART_MAIN);
    lv_obj_set_style_pad_all(login_container, 25, LV_PART_MAIN);
    
    // Create login form title
    lv_obj_t * login_title = lv_label_create(login_container);
    lv_label_set_text(login_title, "USER LOGIN");
    lv_obj_set_style_text_color(login_title, lv_color_hex(0xffffff), LV_PART_MAIN);
    lv_obj_set_style_text_font(login_title, &lv_font_montserrat_20, LV_PART_MAIN);
    lv_obj_set_style_text_align(login_title, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_width(login_title, 450);
    lv_obj_align(login_title, LV_ALIGN_TOP_MID, 0, 0);
    
    // Username container
    lv_obj_t * username_container = lv_obj_create(login_container);
    lv_obj_set_size(username_container, 450, 60);
    lv_obj_align_to(username_container, login_title, LV_ALIGN_OUT_BOTTOM_MID, 0, 20);
    lv_obj_set_style_bg_opa(username_container, LV_OPA_0, LV_PART_MAIN);
    lv_obj_set_style_border_width(username_container, 0, LV_PART_MAIN);
    lv_obj_set_style_pad_all(username_container, 0, LV_PART_MAIN);
    
    // Username label
    lv_obj_t * username_label = lv_label_create(username_container);
    lv_label_set_text(username_label, "用户名");
    lv_obj_set_style_text_color(username_label, lv_color_hex(0xcccccc), LV_PART_MAIN);
    lv_obj_set_style_text_font(username_label, &simfang_16, LV_PART_MAIN);
    lv_obj_align(username_label, LV_ALIGN_TOP_LEFT, 0, 0);
    
    // Username text area
    username_ta = lv_textarea_create(username_container);
    lv_textarea_set_placeholder_text(username_ta, "Enter username");
    lv_textarea_set_one_line(username_ta, true);
    lv_obj_set_size(username_ta, 450, 40);
    lv_obj_align_to(username_ta, username_label, LV_ALIGN_OUT_BOTTOM_LEFT, 0, 5);
    lv_obj_set_style_bg_color(username_ta, lv_color_hex(0x2a3f5f), LV_PART_MAIN);
    lv_obj_set_style_text_color(username_ta, lv_color_hex(0xffffff), LV_PART_MAIN);
    lv_obj_set_style_border_width(username_ta, 1, LV_PART_MAIN);
    lv_obj_set_style_border_color(username_ta, lv_color_hex(0x3a4f6f), LV_PART_MAIN);
    lv_obj_set_style_radius(username_ta, 8, LV_PART_MAIN);
    lv_obj_set_style_pad_all(username_ta, 10, LV_PART_MAIN);
    
    // Password container
    lv_obj_t * password_container = lv_obj_create(login_container);
    lv_obj_set_size(password_container, 450, 60);
    lv_obj_align_to(password_container, username_container, LV_ALIGN_OUT_BOTTOM_LEFT, 0, 10);
    lv_obj_set_style_bg_opa(password_container, LV_OPA_0, LV_PART_MAIN);
    lv_obj_set_style_border_width(password_container, 0, LV_PART_MAIN);
    lv_obj_set_style_pad_all(password_container, 0, LV_PART_MAIN);
    
    // Password label
    lv_obj_t * password_label = lv_label_create(password_container);
    lv_label_set_text(password_label, "密码");
    lv_obj_set_style_text_color(password_label, lv_color_hex(0xcccccc), LV_PART_MAIN);
    lv_obj_set_style_text_font(password_label, &simfang_16, LV_PART_MAIN);
    lv_obj_align(password_label, LV_ALIGN_TOP_LEFT, 0, 0);
    
    // Password text area
    password_ta = lv_textarea_create(password_container);
    lv_textarea_set_placeholder_text(password_ta, "Enter password");
    lv_textarea_set_one_line(password_ta, true);
    lv_textarea_set_password_mode(password_ta, true);
    lv_textarea_set_password_show_time(password_ta, 2000);
    lv_obj_set_size(password_ta, 450, 40);
    lv_obj_align_to(password_ta, password_label, LV_ALIGN_OUT_BOTTOM_LEFT, 0, 5);
    lv_obj_set_style_bg_color(password_ta, lv_color_hex(0x2a3f5f), LV_PART_MAIN);
    lv_obj_set_style_text_color(password_ta, lv_color_hex(0xffffff), LV_PART_MAIN);
    lv_obj_set_style_border_width(password_ta, 1, LV_PART_MAIN);
    lv_obj_set_style_border_color(password_ta, lv_color_hex(0x3a4f6f), LV_PART_MAIN);
    lv_obj_set_style_radius(password_ta, 8, LV_PART_MAIN);
    lv_obj_set_style_pad_all(password_ta, 10, LV_PART_MAIN);
    
    // Error label (initially hidden)
    error_label = lv_label_create(login_container);
    lv_label_set_text(error_label, "");
    lv_obj_set_style_text_color(error_label, lv_color_hex(0xff5555), LV_PART_MAIN);
    lv_obj_set_style_text_font(error_label, &lv_font_montserrat_14, LV_PART_MAIN);
    lv_obj_set_style_text_align(error_label, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
    lv_obj_set_width(error_label, 450);
    lv_obj_align_to(error_label, password_container, LV_ALIGN_OUT_BOTTOM_LEFT, 0, 15);
    lv_obj_add_flag(error_label, LV_OBJ_FLAG_HIDDEN);
    
    // Login button container
    lv_obj_t * button_container = lv_obj_create(login_container);
    lv_obj_set_size(button_container, 450, 60);
    lv_obj_align_to(button_container, error_label, LV_ALIGN_OUT_BOTTOM_LEFT, 0, 10);
    lv_obj_set_style_bg_opa(button_container, LV_OPA_0, LV_PART_MAIN);
    lv_obj_set_style_border_width(button_container, 0, LV_PART_MAIN);
    lv_obj_set_style_pad_all(button_container, 0, LV_PART_MAIN);
    
    // Login button
    lv_obj_t * login_btn = lv_btn_create(button_container);
    lv_obj_set_size(login_btn, 200, 50);
    lv_obj_align(login_btn, LV_ALIGN_CENTER, 0, 0);
    lv_obj_add_event_cb(login_btn, login_btn_event_cb, LV_EVENT_CLICKED, NULL);
    
    // Login button label
    lv_obj_t * login_btn_label = lv_label_create(login_btn);
    lv_label_set_text(login_btn_label, "LOGIN");
    lv_obj_set_style_text_color(login_btn_label, lv_color_hex(0xffffff), LV_PART_MAIN);
    lv_obj_set_style_text_font(login_btn_label, &lv_font_montserrat_18, LV_PART_MAIN);
    lv_obj_center(login_btn_label);
    
    // Set button style
    lv_obj_set_style_bg_color(login_btn, lv_color_hex(0xff6700), LV_PART_MAIN);
    lv_obj_set_style_bg_grad_color(login_btn, lv_color_hex(0xff8c00), LV_PART_MAIN);
    lv_obj_set_style_bg_grad_dir(login_btn, LV_GRAD_DIR_VER, LV_PART_MAIN);
    lv_obj_set_style_radius(login_btn, 10, LV_PART_MAIN);
    lv_obj_set_style_shadow_color(login_btn, lv_color_hex(0xff6700), LV_PART_MAIN);
    lv_obj_set_style_shadow_opa(login_btn, LV_OPA_40, LV_PART_MAIN);
    lv_obj_set_style_shadow_width(login_btn, 25, LV_PART_MAIN);
    lv_obj_set_style_shadow_spread(login_btn, 5, LV_PART_MAIN);
    
    // Create keyboard (initially hidden, positioned at bottom)
    kb = lv_keyboard_create(login_screen);
    lv_obj_set_size(kb, 800, 200);
    lv_obj_align(kb, LV_ALIGN_BOTTOM_MID, 0, 0);
    lv_obj_add_event_cb(kb, kb_event_cb, LV_EVENT_ALL, NULL);
    lv_obj_add_flag(kb, LV_OBJ_FLAG_HIDDEN);
    
    // Assign text areas to keyboard
    lv_keyboard_set_textarea(kb, username_ta);
    
    // Add events to text areas
    lv_obj_add_event_cb(username_ta, ta_event_cb, LV_EVENT_ALL, NULL);
    lv_obj_add_event_cb(password_ta, ta_event_cb, LV_EVENT_ALL, NULL);
    
    // Load the screen
    lv_scr_load(login_screen);
    
    printf("Login screen created successfully.\n");
}

void login_screen_remove(void)
{
    printf("Removing login screen...\n");
    
    if (kb) {
        lv_obj_del(kb);
        kb = NULL;
    }
    
    if (login_screen) {
        lv_obj_del(login_screen);
        login_screen = NULL;
        username_ta = NULL;
        password_ta = NULL;
        error_label = NULL;
    }
    
    printf("Login screen removed.\n");
}