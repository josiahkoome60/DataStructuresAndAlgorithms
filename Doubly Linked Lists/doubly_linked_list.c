#include "doubly_linked_list.h"
#include <stdlib.h>

void insert_page_at_beginning(struct Page** head, char* content) 
{
    // Create a page and add content
    struct Page* new_page = malloc(sizeof(struct Page));
    strcpy(new_page -> content, content);

    // Since you are adding a new node at the head of the list,
    // you need to set this new node as the predecessor to the 
    // immediate previous head allocated.
    if (*head) (*head) -> previous = new_page;
    new_page -> previous = NULL;
    new_page -> next = *head;
    *head = new_page;
    return;
}

void insert_page_at_end(struct Page** head, char* content) {
    // Create a page and add content
    struct Page* new_page = malloc(sizeof(struct Page));
    strcpy(new_page -> content, content);

    if (! *head) {
        *head = new_page;
        return;
    }
    // Navigate to the end of the list (where next is NULL)
    struct Page* current_page = *head;
    while (current_page -> next) 
        current_page = current_page -> next;
    // Insert the page at the end
    current_page -> next = new_page;
    // Update the new page's previous pointer to point at 
    // current page
    new_page -> previous = current_page;
}

void display_list(struct Page* head) {
    struct Page* page = head;
    while (page) {
        printf("%s\n", page -> content);
        page = page -> next;
    }
}

void delete_list(struct Page* head) {
    if (!head)
        return;
    while (head) {
        struct Page* tmp = head;
        head = head -> next;
        free(tmp);
    }
    return;
}
