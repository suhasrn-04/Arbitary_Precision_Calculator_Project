
#include "apc.h"

int addition(Dlist **head1, Dlist **tail1,
             Dlist **head2, Dlist **tail2,
             Dlist **headR, Dlist **tailR)
{
    Dlist *temp1 = *tail1;
    Dlist *temp2 = *tail2;

    int carry = 0;
    int sum, digit;

    while (temp1 != NULL || temp2 != NULL)
    {
        sum = carry;

        // Get digit from first number
        if (temp1 != NULL)
        {
            sum = sum + temp1->data;
            temp1 = temp1->prev;
        }

        // Get digit from second number
        if (temp2 != NULL)
        {
            sum = sum + temp2->data;
            temp2 = temp2->prev;
        }

        // Calculate result digit and carry
        digit = sum % 10;
        carry = sum / 10;

        // Insert result at beginning
        if (dl_insert_first(headR, tailR, digit) == FAILURE)
        {
            return FAILURE;
        }
    }

    // Insert remaining carry
    if (carry != 0)
    {
        if (dl_insert_first(headR, tailR, carry) == FAILURE)
        {
            return FAILURE;
        }
    }

    return SUCCESS;
}

