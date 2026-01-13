cmake_minimum_required(VERSION 3.23)
project(Lists)

add_library(singlyLinkedList singly_linked_list.c)
add_executable(app main.c)

target_link_libraries(app 
PRIVATE singlyLinkedList)
