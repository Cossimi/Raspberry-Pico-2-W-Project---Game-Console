cmake_minimum_required(VERSION 3.17)

set(PICO_BOARD "pico2_w")
set(PICO_SDK_PATH "/home/red/Documents/SM/pico-sdk")
set(PICO_TOOLCHAIN_PATH "/home/red/opt/arm-toolchain/bin")

include(pico_sdk_import.cmake)

project(TuffDodge C CXX ASM)
set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)

pico_sdk_init()

add_executable(TuffDodge
        src/main.c
        src/game/render.c
        src/game/render.h
        src/game/game.h
        src/game/game.c
        src/drivers/mpu6050/mpu6050.h
        src/drivers/mpu6050/mpu6050.c
        src/drivers/lcd/lcd_spi.c
        src/drivers/lcd/lcd_spi.h
        src/drivers/joystick/joystick.c
        src/drivers/joystick/joystick.h
        src/drivers/buzzer/buzzer.c
        src/drivers/buzzer/buzzer.h
        src/drivers/buttons/buttons.h
        src/drivers/buttons/buttons.c
)

target_include_directories(TuffDodge PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/src
)

target_link_libraries(TuffDodge
        pico_stdlib
        pico_cyw43_arch_none
)

pico_add_extra_outputs(TuffDodge)

pico_enable_stdio_usb(TuffDodge 1)
pico_enable_stdio_uart(TuffDodge 0)