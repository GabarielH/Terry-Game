cmake_minimum_required(VERSION 4.0)
project(ProyectoFinal_HGNC C)

set(CMAKE_POLICY_VERSION_MINIMUM 3.5)
set(CMAKE_C_STANDARD 11)

include(FetchContent)
set(FETCHCONTENT_QUIET OFF)

FetchContent_Declare(
        raylib
        URL https://github.com/raysan5/raylib/archive/refs/tags/5.0.zip
)

FetchContent_MakeAvailable(raylib)

add_executable(ProyectoFinal
        src/main.c
        src/escenario.h
        src/escenario.c
        src/menu.c
        src/menu.h
        src/cinematica.h
        src/cinematica.c
        src/jugador.h
        src/jugador.c
        src/final.h
        src/final.c)
target_link_libraries(ProyectoFinal PRIVATE raylib)