cmake_minimum_required(VERSION 3.16)

# 1. 强行跳过 CMake 对裸机编译器的 OS 链接检查
set(CMAKE_TRY_COMPILE_TARGET_TYPE "STATIC_LIBRARY")

# 2. 设置交叉编译目标系统
set(CMAKE_SYSTEM_NAME Generic)
set(CMAKE_SYSTEM_PROCESSOR arm)

# 3. 指定工具链绝对路径
set(TOOLCHAIN_PATH "D:/Environment/arm-gcc/bin")

set(CMAKE_C_COMPILER "${TOOLCHAIN_PATH}/arm-none-eabi-gcc.exe")
set(CMAKE_ASM_COMPILER "${TOOLCHAIN_PATH}/arm-none-eabi-gcc.exe")
set(CMAKE_OBJCOPY "${TOOLCHAIN_PATH}/arm-none-eabi-objcopy.exe")
set(CMAKE_OBJDUMP "${TOOLCHAIN_PATH}/arm-none-eabi-objdump.exe")
set(CMAKE_SIZE "${TOOLCHAIN_PATH}/arm-none-eabi-size.exe")

# 4. 定义工程（包含 C 和 ASM 语言）
project(demo C ASM)

# 5. MCU 硬件架构配置 (GD32F427: Cortex-M4F)
set(CPU_FLAGS "-mcpu=cortex-m4 -mthumb -mfpu=fpv4-sp-d16 -mfloat-abi=hard")
set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} ${CPU_FLAGS} -O0 -g -gdwarf-2 -fdata-sections -ffunction-sections")
set(CMAKE_ASM_FLAGS "${CMAKE_ASM_FLAGS} ${CPU_FLAGS} -x assembler-with-cpp")

# 6. 预定义宏
add_compile_definitions(
    GD32F427
    USE_STDPERIPH_DRIVER
)

# 7. 头文件包含路径
include_directories(
    inc
    Firmware/CMSIS
    Firmware/CMSIS/GD/GD32F4xx/Include
    Firmware/GD32F4xx_standard_peripheral/Include
)

# 8. 搜集 C 源码
file(GLOB_RECURSE C_SOURCES
    "src/*.c"
    "Firmware/GD32F4xx_standard_peripheral/Source/*.c"
    "Firmware/CMSIS/GD/GD32F4xx/Source/system_gd32f4xx.c"
)

# 【核心精准排除1】：从源码列表中剔除 gd32f450i_eval.c
list(FILTER C_SOURCES EXCLUDE REGEX "gd32f450i_eval\\.c$")

# 9. 搜集汇编启动文件
file(GLOB ASM_SOURCES
    "gcc_startup/*.s"
    "gcc_startup/*.S"
)

# 汇总所有源文件
set(SOURCES ${C_SOURCES} ${ASM_SOURCES})

# 10. 链接脚本与链接参数
set(LINKER_SCRIPT ${CMAKE_CURRENT_SOURCE_DIR}/ldscripts/gd32f4xx_flash.ld)

set(CMAKE_EXE_LINKER_FLAGS "${CPU_FLAGS} -T${LINKER_SCRIPT} -Wl,-Map=${CMAKE_BINARY_DIR}/${PROJECT_NAME}.map,--cref -Wl,--gc-sections --specs=nano.specs --specs=nosys.specs")

# 11. 生成最终目标 ELF
add_executable(${PROJECT_NAME}.elf ${SOURCES})

# 12. 编译完成后生成 hex/bin 并输出内存大小
add_custom_command(TARGET ${PROJECT_NAME}.elf POST_BUILD
    COMMAND ${CMAKE_OBJCOPY} -O ihex ${PROJECT_NAME}.elf ${PROJECT_NAME}.hex
    COMMAND ${CMAKE_OBJCOPY} -O binary ${PROJECT_NAME}.elf ${PROJECT_NAME}.bin
    COMMAND ${CMAKE_SIZE} ${PROJECT_NAME}.elf
)