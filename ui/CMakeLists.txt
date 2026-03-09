# ui/CMakeLists.txt

add_library(ui
    screens/boot_screen.c
    screens/login_screen.c
    # screens/gif_screen.c
    screens/car_select_screen.c  
    screens/car_info_screen.c
    assets/images/cars/su7_front.c
    assets/images/cars/su7_side.c
    assets/images/cars/su7_display1.c
    assets/images/cars/su7_display2.c
    assets/images/cars/su7_display3.c
    assets/images/cars/su7_small.c
    assets/images/cars/yu7_front.c
    assets/images/cars/yu7_side.c
    assets/images/cars/yu7_display1.c
    assets/images/cars/yu7_display2.c
    assets/images/cars/yu7_display3.c
    assets/images/cars/yu7_small.c
    # assets/images/cars/car.c
    assets/images/icons/loading_icon.c
    assets/images/icons/car_icon.c
    assets/font/simfang_20.c
    assets/font/simfang_16.c
    assets/font/simfang_24.c
    common/ui_common.h
    ui.c
)

target_include_directories(ui PUBLIC . screens common assets/images)