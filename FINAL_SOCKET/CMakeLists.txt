cmake_minimum_required(VERSION 3.0)

project(final_socket LANGUAGES C)

add_executable(final_socket main.c)

install(TARGETS final_socket RUNTIME DESTINATION bin)
