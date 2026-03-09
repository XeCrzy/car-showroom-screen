cmake_minimum_required(VERSION 3.12)

set(CMAKE_C_COMPILER "/usr/local/arm/5.4.0/usr/bin/arm-linux-gcc")
set(CMAKE_CXX_COMPILER "/usr/local/arm/5.4.0/usr/bin/arm-linux-g++")

project(lvgl_car)

set(CMAKE_BUILD_TYPE Debug)
set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -g -rdynamic")


include_directories(.)
# add_subdirectory(lvgl)
# add_subdirectory(lv_drivers)
add_subdirectory(./ui)

# 正确创建主可执行文件
add_executable(${PROJECT_NAME} main.c)

# 链接所需的库
target_link_libraries(${PROJECT_NAME}
    PRIVATE
        ui
        ${CMAKE_CURRENT_SOURCE_DIR}/liblvgl.so
        m
)
