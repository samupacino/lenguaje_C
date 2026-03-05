cmake_minimum_required(VERSION 3.0)

project(servidor_socket_ultimo LANGUAGES C)

add_executable(servidor_socket_ultimo main.c)

install(TARGETS servidor_socket_ultimo RUNTIME DESTINATION bin)
