#include <strings.h>
#include <unistd.h>
#include "singly_linked_list.h"

int main() {
    // Create the first page manually
    struct Page* starting_point = NULL;

    // Push one page to the beginning of the list
    char page0[] = "Arigato Gazaimas";
    push_page_to_front(&starting_point, page0);

    // Push another page
    char page11[] = "How are you doing all of you folks?";
    push_page_to_front(&starting_point, page11);

    // Pushing pages at the end of the list.
    char page1[] = "Hello World!";
    push_page_to_end(&starting_point, page1);

    // Add a new page at the beginning of the list;
    char page2[] = "My name is Josiah Koome.";
    push_page_to_end(&starting_point, page2);

    // Add another new page at the beginning of the list;
    char page3[] = "Slowly but surely I will learn data structures.";
    push_page_to_end(&starting_point, page3);

    // Display the entire list 
    print_entire_list(starting_point);

    // delete the entire list 
    delete_entire_manual(&starting_point);
}

