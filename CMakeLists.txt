cmake_minimum_required(VERSION 3.22)

#
# This file is generated only once,
# and is not re-generated if converter is called multiple times.
#
# User is free to modify the file as much as necessary
#

# Setup compiler settings
set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS ON)


# Define the build type
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE "Debug")
endif()

# Set the project name
set(CMAKE_PROJECT_NAME mobile_robot)

# Enable compile command to ease indexing with e.g. clangd
set(CMAKE_EXPORT_COMPILE_COMMANDS TRUE)

# Core project settings
project(${CMAKE_PROJECT_NAME})
message("Build type: " ${CMAKE_BUILD_TYPE})

# Enable CMake support for ASM and C languages
enable_language(C ASM)

# Create an executable object type
add_executable(${CMAKE_PROJECT_NAME})

# Add STM32CubeMX generated sources
add_subdirectory(cmake/stm32cubemx)

# Link directories setup
target_link_directories(${CMAKE_PROJECT_NAME} PRIVATE
    # Add user defined library search paths
    "C:/Users/pawel/STM32Cube/Repository/Packs/ARM/CMSIS/5.7.0/CMSIS/DSP/Lib/GCC"
)

# Add sources to executable
target_sources(${CMAKE_PROJECT_NAME} PRIVATE
    # Add user sources here
    Core/Src/uart_msg.c
    Core/Src/motor.c
    Drivers/VL53L0X/Src/vl53l0x_api.c
    Drivers/VL53L0X/Src/vl53l0x_api_calibration.c
    Drivers/VL53L0X/Src/vl53l0x_api_core.c
    Drivers/VL53L0X/Src/vl53l0x_api_ranging.c
    Drivers/VL53L0X/Src/vl53l0x_api_strings.c
    Drivers/VL53L0X/Inc/vl53l0x_api.h
    Drivers/VL53L0X/Inc/vl53l0x_api_calibration.h
    Drivers/VL53L0X/Inc/vl53l0x_api_core.h
    Drivers/VL53L0X/Inc/vl53l0x_api_ranging.h
    Drivers/VL53L0X/Inc/vl53l0x_api_strings.h
    Drivers/VL53L0X/Inc/vl53l0x_def.h
    Drivers/VL53L0X/Inc/vl53l0x_device.h
    Drivers/VL53L0X/Inc/vl53l0x_i2c_platform.h
    Drivers/VL53L0X/Inc/vl53l0x_interrupt_threshold_settings.h
    Drivers/VL53L0X/Inc/vl53l0x_platform.h
    Drivers/VL53L0X/Inc/vl53l0x_platform_log.h
    Drivers/VL53L0X/Inc/vl53l0x_tuning.h
    Drivers/VL53L0X/Inc/vl53l0x_types.h
    Drivers/VL53L0X/Src/vl53l0x_platform.c
    Core/Src/distance_sensor.c
    Core/Src/filter.c
    Core/Src/logger.c
    Core/Src/pid_controller.c
)

# Add include paths
target_include_directories(${CMAKE_PROJECT_NAME} PRIVATE
    # Add user defined include paths
    Drivers/VL53L0X/Inc
    Drivers/CMSIS/DSP/Include
    Drivers/CMSIS/Core/Include
)

# Add project symbols (macros)
target_compile_definitions(${CMAKE_PROJECT_NAME} PRIVATE
    # Add user defined symbols
)

# Remove wrong libob.a library dependency when using cpp files
list(REMOVE_ITEM CMAKE_C_IMPLICIT_LINK_LIBRARIES ob)

# Add linked libraries
target_link_libraries(${CMAKE_PROJECT_NAME}
    stm32cubemx
    arm_cortexM7lfsp_math
    m
    # Add user defined libraries
)

target_link_options(${CMAKE_PROJECT_NAME} PRIVATE
    -Wl,-u,_scanf_float
)
