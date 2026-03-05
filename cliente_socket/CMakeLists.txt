cmake_minimum_required(VERSION 3.0)

project(cliente_socket LANGUAGES C)

add_executable(cliente_socket main.c)

install(TARGETS cliente_socket RUNTIME DESTINATION bin)
