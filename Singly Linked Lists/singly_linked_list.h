#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define PAGESIZE 127
#define KEY 4

struct Page {
    char content[PAGESIZE];
    struct Page* next_page;
};

void push_page_to_front(struct Page** head, char* content);
void push_page_to_end(struct Page** head, char* content);
void pop_front_page(struct Page** head);
void print_entire_list(struct Page* head);
void delete_entire_manual(struct Page** head);
