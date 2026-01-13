cmake_minimum_required(VERSION 3.23)
project(DoublyLinkedLists)

add_library(doublyLinkedList doubly_linked_list.c)
add_executable(app main.c) 

# Link the doublyLinkedList library to the app
target_link_libraries(app PRIVATE doublyLinkedList)


