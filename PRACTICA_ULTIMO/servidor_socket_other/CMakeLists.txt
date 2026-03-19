cmake_minimum_required(VERSION 3.0)

project(servidor_socket_other LANGUAGES C)

add_executable(servidor_socket_other main.c)

install(TARGETS servidor_socket_other RUNTIME DESTINATION bin)
