#include "apc.h"
int dl_insert_last(Dlist **head, Dlist **tail, int data)

{
    // Allocate memory
    Dlist *new = malloc(sizeof(Dlist));

    if (new == NULL)
    {
        return FAILURE;
    }

    // Initialize new node
    new->data = data;
    new->prev = NULL;
    new->next = NULL;

    // If list is empty
    if (*head == NULL)
    {
        *head = new;
        *tail = new;
        return SUCCESS;
    }

    // Insert at last
    new->prev = *tail;
    (*tail)->next = new;

    *tail = new;

    return SUCCESS;
}

