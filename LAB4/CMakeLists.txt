cmake_minimum_required(VERSION 4.2)
project(OS_Lab4 C)

set(CMAKE_C_STANDARD 23)

add_library(impl1 SHARED impl1.c)
add_library(impl2 SHARED impl2.c)
target_link_libraries(impl1 m)
target_link_libraries(impl2 m)

add_executable(prog1 prog1.c)
target_link_libraries(prog1 impl1)

add_executable(prog2 prog2.c)
target_link_libraries(prog2 ${CMAKE_DL_LIBS})

add_executable(test test.c)
target_link_libraries(test ${CMAKE_DL_LIBS} m)





