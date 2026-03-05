cmake_minimum_required(VERSION 3.0)

project(socket_servidor LANGUAGES C)

add_executable(socket_servidor main.c)

install(TARGETS socket_servidor RUNTIME DESTINATION bin)
