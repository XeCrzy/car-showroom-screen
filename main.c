#include <stdio.h>
#include <signal.h>
#include <execinfo.h>
#include "lvgl/lvgl.h"
#include "lv_drivers/display/fbdev.h"
#include "lv_drivers/indev/evdev.h"
#include <unistd.h>
#include <pthread.h>
#include <time.h>
#include <sys/time.h>
#include "ui/ui.h"

#define DISP_BUF_SIZE (800 * 480 / 10)  // 减小缓冲区大小

// 段错误信号处理函数
void signal_handler(int sig) {
    void *array[10];
    size_t size;
    
    printf("Segmentation fault! Signal: %d\n", sig);
    
    // 获取堆栈信息
    size = backtrace(array, 10);
    
    // 打印堆栈信息
    backtrace_symbols_fd(array, size, STDERR_FILENO);
    
    exit(1);
}

int main(void)
{
    // 注册信号处理
    signal(SIGSEGV, signal_handler);
    
    /* LittlevGL init */
    lv_init();

    // 配置显示接口
    fbdev_init();

    // 显示缓冲区
    static lv_color_t buf[DISP_BUF_SIZE];
    static lv_disp_draw_buf_t disp_buf;
    lv_disp_draw_buf_init(&disp_buf, buf, NULL, DISP_BUF_SIZE);

    // 设置显示驱动 - 修复重复注册问题
    static lv_disp_drv_t disp_drv;
    lv_disp_drv_init(&disp_drv);
    disp_drv.draw_buf = &disp_buf;
    disp_drv.flush_cb = fbdev_flush;
    disp_drv.hor_res = 800;
    disp_drv.ver_res = 480;
    lv_disp_t * disp = lv_disp_drv_register(&disp_drv);  // 只注册一次

    // 初始化输入接口
    evdev_init();
    static lv_indev_drv_t indev_drv_1;
    lv_indev_drv_init(&indev_drv_1);
    indev_drv_1.type = LV_INDEV_TYPE_POINTER;
    indev_drv_1.read_cb = evdev_read;
    lv_indev_drv_register(&indev_drv_1);


    printf("UI initialization starting...\n");
    
    // 初始化UI
    ui_init();
    
    printf("UI initialization completed.\n");

    while(1) {
        lv_timer_handler();
        usleep(5000);
    }
    return 0;
}

/* Set in lv_conf.h as `LV_TICK_CUSTOM_SYS_TIME_EXPR` */
uint32_t custom_tick_get(void)
{
    static uint64_t start_ms = 0;
    if(start_ms == 0) {
        struct timeval tv_start;
        gettimeofday(&tv_start, NULL);
        start_ms = (tv_start.tv_sec * 1000000 + tv_start.tv_usec) / 1000;
    }

    struct timeval tv_now;
    gettimeofday(&tv_now, NULL);
    uint64_t now_ms;
    now_ms = (tv_now.tv_sec * 1000000 + tv_now.tv_usec) / 1000;

    uint32_t time_ms = now_ms - start_ms;
    return time_ms;
}