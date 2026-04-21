cmake_minimum_required(VERSION 4.2)
project(parqueadero)

set(CMAKE_CXX_STANDARD 20)

add_executable(parqueadero
        main.cpp
        mapa.cpp
        sistema.cpp
        vehiculos.cpp
)

