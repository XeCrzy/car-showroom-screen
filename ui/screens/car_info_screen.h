#ifndef CAR_INFO_SCREEN_H
#define CAR_INFO_SCREEN_H

#include "lvgl/lvgl.h"

void car_info_screen_create(void);
void car_info_screen_remove(void);
void car_info_screen_set_model(const char* model);

#endif