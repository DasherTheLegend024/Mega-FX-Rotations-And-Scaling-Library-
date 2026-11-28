cmake_minimum_required(VERSION 3.16)
project(mega_rot_scale C)

# Set SGDK root via -DSGDK=/path/to/sgdk or environment
if(NOT DEFINED SGDK)
    set(SGDK $ENV{SGDK})
endif()
if(NOT SGDK)
    message(FATAL_ERROR "SGDK path not set. Pass -DSGDK=/path/to/sgdk")
endif()

set(CMAKE_SYSTEM_NAME Generic)
set(CMAKE_C_COMPILER ${SGDK}/bin/m68k-elf-gcc)
set(CMAKE_TRY_COMPILE_TARGET_TYPE STATIC_LIBRARY)

include_directories(${SGDK}/inc src)

add_executable(rom.elf src/main.c src/rotlib.c)
target_compile_options(rom.elf PRIVATE -m68000 -Wall -O2)
target_link_options(rom.elf PRIVATE -T${SGDK}/md.ld -nostdlib)

add_custom_command(TARGET rom.elf POST_BUILD
    COMMAND ${SGDK}/bin/m68k-elf-objcopy -O binary rom.elf rom.bin
    COMMENT "Generating ROM binary")