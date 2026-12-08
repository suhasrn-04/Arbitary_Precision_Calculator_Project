
#include "apc.h"

int subtraction(Dlist **head1, Dlist **tail1,
                Dlist **head2, Dlist **tail2,
                Dlist **headR, Dlist **tailR)
{
    Dlist *temp1 = *tail1;
    Dlist *temp2 = *tail2;

    int borrow = 0;
    int diff;

    while (temp1 != NULL || temp2 != NULL)
    {
        int digit1 = 0;
        int digit2 = 0;

        if (temp1 != NULL)
        {
            digit1 = temp1->data;
            temp1 = temp1->prev;
        }

        if (temp2 != NULL)
        {
            digit2 = temp2->data;
            temp2 = temp2->prev;
        }

        diff = digit1 - borrow - digit2;

        if (diff < 0)
        {
            diff = diff + 10;
            borrow = 1;
        }
        else
        {
            borrow = 0;
        }

        if (dl_insert_first(headR, tailR, diff) == FAILURE)
        {
            return FAILURE;
        }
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
