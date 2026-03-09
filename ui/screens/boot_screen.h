#ifndef BOOT_SCREEN_H
#define BOOT_SCREEN_H

#include "lvgl/lvgl.h"

void boot_screen_create(void);
void boot_screen_update_progress(int value);
void boot_screen_remove(void);

#endif