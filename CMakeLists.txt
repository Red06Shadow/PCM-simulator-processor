
#No tengo
#Version 1.0

option(DEBUG "debug" OFF)
option(USINGWCARACTER "Usa los caracteres wchar_t para las rutas de archivos" ON)


cmake_minimum_required(VERSION 3.30)
project(pcm-0.1.0-16bits)
set(CMAKE_CXX_STANDARD 17)

include_directories(include class)
link_directories(libs)

add_executable(pcm-0.1.0-16bits 
class/ram/ram.cpp
class/io/io.cpp
class/nucleo/nucleo.cpp
class/cpu/cpu.cpp
src/main.cpp
)

link_directories(${CMAKE_SOURCE_DIR}/libme/lib)
target_link_libraries(pcm-0.1.0-16bits PRIVATE Pathcch ${CMAKE_SOURCE_DIR}/libs/wdebuger/libwdebuger.a ${CMAKE_SOURCE_DIR}/libs/stda/libstda-v0.2.0.a)