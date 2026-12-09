
#include "apc.h"

void print_list(Dlist *head)
{
    // Check if list is empty
    if (head == NULL)
    {
        printf("List is empty\n");
        return;
    }

    Dlist *temp = head;

    // Traverse and print
    while (temp != NULL)
    {
        printf("%d", temp->data);

        temp = temp->next;
    }

    printf("\n");
}
