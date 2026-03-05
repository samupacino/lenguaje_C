cmake_minimum_required(VERSION 3.0)

project(comenzando LANGUAGES C)

add_executable(comenzando main.c)

install(TARGETS comenzando RUNTIME DESTINATION bin)
