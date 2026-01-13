#include "singly_linked_list.h"

/* This code mostly handles heap memory. */
void push_page_to_front(struct Page** first_page, char* content) {
    // Create a new page 
    struct Page* new_first_page = malloc(sizeof(struct Page));

    // fill the new page with appropriate content
    strcpy(new_first_page -> content, content);
    new_first_page -> next_page = *first_page;

    // Make the new page to be the first 
    *first_page = new_first_page;
    return;
}

/* *
 * - push_page_to_end firstly creates a new page with malloc() and fills it in 
 *   with the appropriate content.
 * - It then checks to see whether *head (pointer to a page) is NULL.
 * - If *head is NULL, it replaces the value *head with the address of the new page created
 *   and returns.
 * - Otherwise, a variable current_page is created, which acts as a navigator (using a while loop) 
 *   to the end of the list, where the value current_page -> next is NULL.
 * - The function then replaces this NULL value with the address of the new page.
 * */

void push_page_to_end(struct Page** head, char* content) {
    // Create a new page
    struct Page* new_page = malloc(sizeof(struct Page));
    // Fill the new page with appropriate content
    strcpy(new_page -> content, content);
    new_page -> next_page = NULL;

    // Make new_page to be the head if *head is NULL.
    if (! *head) {
        *head = new_page;
        return;
    }
    // Navigate to the tail of the list
    struct Page* current_page = *head;
    while (current_page -> next_page) 
        current_page = current_page -> next_page;
    // Replace the NULL value with the address of the
    // new page.
    current_page -> next_page = new_page;
    return;
}

// Deletes the front/most recent page (pops it).
void pop_front_page(struct Page** head) {
    if (! *head) return;
    struct Page* tmp = *head; 
    *head = tmp -> next_page;
    free(tmp);
}

// Navigates the entire list (from recent to oldest)
void print_entire_list(struct Page* head) {
    while (head) {
        printf("%s\n", head -> content);
        head = head -> next_page;
    }
    return;
}

// Deletes all the pages from the most recent to the oldest page
void delete_entire_manual(struct Page** head) {
    while (*head) 
        pop_front_page(head);
    return;
}
