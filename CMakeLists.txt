cmake_minimum_required(VERSION 3.22)
project(button)

set(BUTTON_SRC button.c)
set(INCLUDE_DIRS .)

add_library(button STATIC
    ${BUTTON_SRC}
        )

target_include_directories(button PUBLIC ${INCLUDE_DIRS})
target_link_libraries(button)

#host test
add_executable(button_test main.c)
target_link_libraries(button_test button)

