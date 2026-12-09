
#include "apc.h"

/* Insert a digit at the end */
static int append_digit(Dlist **head, Dlist **tail, int data)
{
    Dlist *new = malloc(sizeof(Dlist));

    if (new == NULL)
        return FAILURE;

    new->data = data;
    new->prev = *tail;
    new->next = NULL;

    if (*head == NULL)
    {
        *head = new;
        *tail = new;
    }
    else
    {
        (*tail)->next = new;
        *tail = new;
    }

    return SUCCESS;
}

/* Insert a digit at the beginning */
static int prepend_digit(Dlist **head, Dlist **tail, int data)
{
    Dlist *new = malloc(sizeof(Dlist));

    if (new == NULL)
        return FAILURE;

    new->data = data;
    new->prev = NULL;
    new->next = *head;

    if (*head == NULL)
    {
        *head = new;
        *tail = new;
    }
    else
    {
        (*head)->prev = new;
        *head = new;
    }

    return SUCCESS;
}

/* Remove leading zeros */
static void remove_zeros(Dlist **head, Dlist **tail)
{
    while (*head != NULL &&
           *head != *tail &&
           (*head)->data == 0)
    {
        Dlist *temp = *head;

        *head = (*head)->next;
        (*head)->prev = NULL;

        free(temp);
    }
}

/* Compare two positive numbers
   Returns 1 if a > b
          -1 if a < b
           0 if equal
*/
static int compare_numbers(Dlist *a, Dlist *b)
{
    int len1 = 0, len2 = 0;

    while (a != NULL)
    {
        len1++;
        a = a->next;
    }

    while (b != NULL)
    {
        len2++;
        b = b->next;
    }

    if (len1 > len2)
        return 1;

    if (len1 < len2)
        return -1;

    while (a != NULL || b != NULL)
    {
        /* This traversal is handled below using
           the original head pointers. */
        break;
    }

    return 0;
}

/* Compare two numbers correctly */
static int compare(Dlist *a, Dlist *b)
{
    int len1 = 0, len2 = 0;
    Dlist *p = a;
    Dlist *q = b;

    while (p != NULL)
    {
        len1++;
        p = p->next;
    }

    while (q != NULL)
    {
        len2++;
        q = q->next;
    }

    if (len1 > len2)
        return 1;

    if (len1 < len2)
        return -1;

    while (a != NULL && b != NULL)
    {
        if (a->data > b->data)
            return 1;

        if (a->data < b->data)
            return -1;

        a = a->next;
        b = b->next;
    }

    return 0;
}

/* Free a temporary DLL */
static void free_list(Dlist **head, Dlist **tail)
{
    Dlist *temp = *head;

    while (temp != NULL)
    {
        Dlist *next = temp->next;
        free(temp);
        temp = next;
    }

    *head = NULL;
    *tail = NULL;
}

/* Subtract b from a (a must be >= b) */
static int subtract_numbers(Dlist *a, Dlist *b,
                            Dlist **result,
                            Dlist **result_tail)
{
    int borrow = 0;

    Dlist *p = a;
    Dlist *q = b;

    while (p != NULL)
    {
        int digit1 = p->data;
        int digit2 = 0;

        if (q != NULL)
        {
            digit2 = q->data;
            q = q->prev;
        }

        int diff = digit1 - digit2 - borrow;

        if (diff < 0)
        {
            diff += 10;
            borrow = 1;
        }
        else
        {
            borrow = 0;
        }

        if (prepend_digit(result, result_tail, diff) == FAILURE)
            return FAILURE;

        p = p->prev;
    }

    remove_zeros(result, result_tail);

    return SUCCESS;
}

/* Division function */
int division(Dlist **head1, Dlist **tail1,
             Dlist **head2, Dlist **tail2,
             Dlist **headR, Dlist **tailR)
{
    if (*head1 == NULL || *head2 == NULL)
        return FAILURE;

    /* Check division by zero */
    Dlist *check = *head2;

    while (check != NULL)
    {
        if (check->data != 0)
            break;

        check = check->next;
    }

    if (check == NULL)
    {
        printf("Error: Division by zero\n");
        return FAILURE;
    }

    /* Remainder DLL */
    Dlist *rem_head = NULL;
    Dlist *rem_tail = NULL;

    /* Traverse dividend from left to right */
    Dlist *temp = *head1;

    while (temp != NULL)
    {
        /* Bring down next digit */
        if (append_digit(&rem_head, &rem_tail,
                         temp->data) == FAILURE)
        {
            free_list(&rem_head, &rem_tail);
            return FAILURE;
        }

        remove_zeros(&rem_head, &rem_tail);

        int quotient_digit = 0;

        /* Repeatedly subtract divisor */
        while (compare(rem_head, *head2) >= 0)
        {
            Dlist *sub_head = NULL;
            Dlist *sub_tail = NULL;

            if (subtract_numbers(rem_tail, *tail2,
                                 &sub_head, &sub_tail) == FAILURE)
            {
                free_list(&rem_head, &rem_tail);
                free_list(&sub_head, &sub_tail);
                return FAILURE;
            }

            free_list(&rem_head, &rem_tail);

            rem_head = sub_head;
            rem_tail = sub_tail;

            quotient_digit++;
        }

        /* Store quotient digit */
        if (append_digit(headR, tailR,
                         quotient_digit) == FAILURE)
        {
            free_list(&rem_head, &rem_tail);
            return FAILURE;
        }

        temp = temp->next;
    }

    /* Remove leading zeros from quotient */
    remove_zeros(headR, tailR);

    free_list(&rem_head, &rem_tail);

    return SUCCESS;
}
