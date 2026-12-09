
#include "apc.h"

int multiplication(Dlist **head1, Dlist **tail1,
                   Dlist **head2, Dlist **tail2,
                   Dlist **headR, Dlist **tailR)
{
    Dlist *temp1 = *tail1;
    Dlist *temp2 = *tail2;

    int n1 = 0, n2 = 0;

    // Count digits in first number
    for (Dlist *t = *head1; t != NULL; t = t->next)
        n1++;

    // Count digits in second number
    for (Dlist *t = *head2; t != NULL; t = t->next)
        n2++;

    // Create result DLL with zeros
    for (int i = 0; i < n1 + n2; i++)
    {
        if (dl_insert_last(headR, tailR, 0) == FAILURE)
            return FAILURE;
    }

    Dlist *start = *tailR;

    // Multiply digit by digit
    while (temp1 != NULL)
    {
        int carry = 0;
        temp2 = *tail2;

        Dlist *pos = start;

        while (temp2 != NULL)
        {
            int product = (temp1->data * temp2->data)
                          + pos->data + carry;

            pos->data = product % 10;
            carry = product / 10;

            temp2 = temp2->prev;
            pos = pos->prev;
        }

        // Store remaining carry
        if (pos != NULL)
            pos->data += carry;

        temp1 = temp1->prev;
        start = start->prev;
    }

    // Remove leading zeros
    while (*headR != *tailR && (*headR)->data == 0)
    {
        Dlist *temp = *headR;

        *headR = (*headR)->next;
        (*headR)->prev = NULL;

        free(temp);
    }

    return SUCCESS;
}
