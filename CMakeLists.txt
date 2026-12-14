cmake_minimum_required(VERSION 3.14)
project(c_bsp_core VERSION 0.1.0 LANGUAGES C)

set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)

add_library(bsp_core STATIC
    src/bsp_ringbuf.c
    src/bsp_crc16.c
    src/bsp_pid.c
    src/bsp_filter.c
    src/bsp_timer.c
)
target_include_directories(bsp_core PUBLIC include)

enable_testing()
add_executable(test_bsp_core tests/test_bsp_core.c)
target_link_libraries(test_bsp_core PRIVATE bsp_core)
if(UNIX)
    target_link_libraries(test_bsp_core PRIVATE m)
endif()
add_test(NAME bsp_core_unit_tests COMMAND test_bsp_core)
