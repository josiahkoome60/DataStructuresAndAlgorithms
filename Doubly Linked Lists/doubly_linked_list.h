#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define PAGESIZE 64

struct Page {
    struct Page* previous;
    char content[PAGESIZE];
    struct Page* next;
};

// Insert a node at the head of a doubly-linked list
void insert_page_at_beginning(struct Page** head, char* content);

// Insert a node at the end of the list
void insert_page_at_end(struct Page** head, char* content);

// Display (print) the list
void display_list(struct Page* head);

// free the memory used by the nodes;
void delete_list(struct Page* head);
