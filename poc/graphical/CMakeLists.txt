cmake_minimum_required(VERSION 3.10)

project(Sfml_Poc)

find_package(SFML 2.5 COMPONENTS window graphics network audio REQUIRED)

add_executable(Sfml_Poc main.cpp Sfml_Poc.cpp)

target_link_libraries(Sfml_Poc sfml-window sfml-graphics sfml-network sfml-audio)