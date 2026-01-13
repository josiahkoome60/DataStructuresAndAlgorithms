#include "doubly_linked_list.h"

int main() {
    struct Page* head = NULL;

    // Insert page at beginning
    char page0[] = "Arigato Kazaimas";
    insert_page_at_beginning(&head, page0);

    // Insert page at beginning
    char pageFoo[] = "Flexing my Japanese a little bit";
    insert_page_at_beginning(&head, pageFoo);

    // Add page1 to the manual.
    char page1[] = "Hello world!";
    insert_page_at_end(&head, page1);

    // Add page2 to the manual.
    char page2[] = "My name is Josiah Koome.";
    insert_page_at_end(&head, page2);

    // Add page3 to the manual.
    char page3[] = "I am learning data structures and algorithms";
    insert_page_at_end(&head, page3);

    // display the entire list.
    display_list(head);

    // free heap memory once you are done with the list.
    delete_list(head);

    return 0;

}
