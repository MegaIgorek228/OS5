cmake_minimum_required(VERSION 3.20)
project(Lab5 C)

set(CMAKE_C_STANDARD 11)

#папка bin/ для всех артефактов
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

#библиотеки
add_library(impl1 SHARED lib1.c)
target_link_libraries(impl1 PRIVATE m)

add_library(impl2 SHARED lib2.c)
target_link_libraries(impl2 PRIVATE m)

#программа 1
add_executable(prog1 prog1.c)
target_link_libraries(prog1 PRIVATE impl1 m)

#программа 2
add_executable(prog2 prog2.c)
target_link_libraries(prog2 PRIVATE dl m)
