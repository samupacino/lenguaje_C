cmake_minimum_required(VERSION 3.0)

project(cliente_socket_other LANGUAGES C)

add_executable(cliente_socket_other main.c)

install(TARGETS cliente_socket_other RUNTIME DESTINATION bin)
