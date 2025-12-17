# Generated Cmake Pico project file

cmake_minimum_required(VERSION 3.13)

set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Initialise pico_sdk from installed location
# (note this can come from environment, CMake cache etc)

# == DO NOT EDIT THE FOLLOWING LINES for the Raspberry Pi Pico VS Code Extension to work ==
if(WIN32)
    set(USERHOME $ENV{USERPROFILE})
else()
    set(USERHOME $ENV{HOME})
endif()
set(sdkVersion 2.2.0)
set(toolchainVersion 13_3_Rel1)
set(picotoolVersion 2.2.0-a4)
set(picoVscode ${USERHOME}/.pico-sdk/cmake/pico-vscode.cmake)

if (EXISTS ${picoVscode})
    include(${picoVscode})
endif()
# ====================================================================================
set(PICO_BOARD pico_w CACHE STRING "Board type")

# Pull in Raspberry Pi Pico SDK (must be before project)
include(pico_sdk_import.cmake)

# include FreeRTOS kernel
set(FREERTOS_KERNEL_PATH D:/FreeRTOS/FreeRTOS-LTS/FreeRTOS/FreeRTOS-Kernel)
include(FreeRTOS_Kernel_import.cmake)

project(LED_strip_driver C CXX ASM)

# Initialise the Raspberry Pi Pico SDK
pico_sdk_init()

# Add executable. Default name is the project name, version 0.1

add_executable(LED_strip_driver 
    LED_strip_driver.c
    src/mqtt_client.c )

pico_set_program_name(LED_strip_driver "LED_strip_driver")
pico_set_program_version(LED_strip_driver "0.1")

# Modify the below lines to enable/disable output over UART/USB
pico_enable_stdio_uart(LED_strip_driver 0)
pico_enable_stdio_usb(LED_strip_driver 1)

# Add the standard library to the build
target_link_libraries(LED_strip_driver
        pico_stdlib)

# Add the standard include files to the build
target_include_directories(LED_strip_driver PRIVATE
        ${CMAKE_CURRENT_LIST_DIR}
        include
)

# Add any user requested libraries
target_link_libraries(LED_strip_driver 
        hardware_spi
        #pico_cyw43_arch_lwip_sys_freertos
        pico_cyw43_arch_lwip_threadsafe_background
        #lwip_threadsafe_background
        FreeRTOS-Kernel-Heap4
        pico_lwip_mqtt
        )

pico_add_extra_outputs(LED_strip_driver)

