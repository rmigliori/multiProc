cmake_minimum_required(VERSION 3.13)

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Debug CACHE STRING "Build type" FORCE)
endif()

set(PICO_SDK_PATH "/home/roberto-migliori/.pico-sdk/sdk/2.3.0")
set(PICO_BOARD pico2_w CACHE STRING "Board type")
include(${PICO_SDK_PATH}/pico_sdk_init.cmake)

project(piPicoProject C CXX ASM)
set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_C_FLAGS_DEBUG "${CMAKE_C_FLAGS_DEBUG} -O0 -g3")
set(CMAKE_CXX_FLAGS_DEBUG "${CMAKE_CXX_FLAGS_DEBUG} -O0 -g3")

pico_sdk_init()

set(FREERTOS_KERNEL_PATH "${CMAKE_CURRENT_SOURCE_DIR}/../FreeRTOS-Kernel")

add_executable(piPico
    main.c
    ${FREERTOS_KERNEL_PATH}/croutine.c
    ${FREERTOS_KERNEL_PATH}/event_groups.c
    ${FREERTOS_KERNEL_PATH}/list.c
    ${FREERTOS_KERNEL_PATH}/queue.c
    ${FREERTOS_KERNEL_PATH}/stream_buffer.c
    ${FREERTOS_KERNEL_PATH}/tasks.c
    ${FREERTOS_KERNEL_PATH}/timers.c
    ${FREERTOS_KERNEL_PATH}/portable/ThirdParty/GCC/RP2350_ARM_NTZ/non_secure/port.c
    ${FREERTOS_KERNEL_PATH}/portable/ThirdParty/GCC/RP2350_ARM_NTZ/non_secure/portasm.c
    ${FREERTOS_KERNEL_PATH}/portable/MemMang/heap_4.c
)

target_include_directories(piPico PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${FREERTOS_KERNEL_PATH}/include
    ${FREERTOS_KERNEL_PATH}/portable/ThirdParty/GCC/RP2350_ARM_NTZ/non_secure
)

target_link_libraries(piPico PRIVATE pico_stdlib pico_cyw43_arch_none pico_multicore hardware_clocks hardware_exception)
target_compile_options(piPico PRIVATE -O0 -g3)

pico_enable_stdio_usb(piPico 0)
pico_enable_stdio_uart(piPico 1)

target_compile_definitions(piPico PRIVATE
    FREERTOS_PORT=GCC_ARM_CM33_NTZ
)

pico_add_extra_outputs(piPico)
