
#include "apc.h"

// Validate input number
int validate_number(char *str)
{
    int i = 0;

    if (str[0] == '+' || str[0] == '-')
        i++;

    if (str[i] == '\0')
        return FAILURE;

    for (; str[i] != '\0'; i++)
    {
        if (str[i] < '0' || str[i] > '9')
            return FAILURE;
    }

    return SUCCESS;
}

// Get sign
int get_sign(char *str)
{
    return (str[0] == '-');
}

// Compare two DLL numbers
int compare_lists(Dlist *head1, Dlist *head2)
{
    int len1 = 0, len2 = 0;

    Dlist *temp1 = head1;
    Dlist *temp2 = head2;

    while (temp1 != NULL)
    {
        len1++;
        temp1 = temp1->next;
    }

    while (temp2 != NULL)
    {
        len2++;
        temp2 = temp2->next;
    }

    if (len1 > len2)
        return 1;

    if (len1 < len2)
        return -1;

    temp1 = head1;
    temp2 = head2;

    while (temp1 != NULL)
    {
        if (temp1->data > temp2->data)
            return 1;

        if (temp1->data < temp2->data)
            return -1;

        temp1 = temp1->next;
        temp2 = temp2->next;
    }

    return 0;
}

// Convert string into DLL
int convert_to_list(char *str, Dlist **head, Dlist **tail)
{
    int i = 0;

    if (str[0] == '+' || str[0] == '-')
        i++;

    while (str[i] == '0' && str[i + 1] != '\0')
        i++;

    for (; str[i] != '\0'; i++)
    {
        if (dl_insert_last(head, tail, str[i] - '0') == FAILURE)
            return FAILURE;
    }

    return SUCCESS;
}

// Check whether result is zero
int is_zero(Dlist *head)
{
    while (head != NULL)
    {
        if (head->data != 0)
            return 0;

        head = head->next;
    }

    return 1;
}

// Main function
int main(int argc, char *argv[])
{
    Dlist *head1 = NULL, *tail1 = NULL;
    Dlist *head2 = NULL, *tail2 = NULL;
    Dlist *headR = NULL, *tailR = NULL;

    char operator;

    int sign1, sign2;
    int result_sign = 0;
    int status = FAILURE;
    int cmp;

    if (argc != 4)
    {
        printf("Usage: ./APC.out operand1 operator operand2\n");
        return FAILURE;
    }

    operator = argv[2][0];

    if (argv[2][1] != '\0')
    {
        printf("Invalid operator\n");
        return FAILURE;
    }

    if (operator == '*')
        operator = 'x';

    if (operator != '+' && operator != '-' &&
        operator != 'x' && operator != '/')
    {
        printf("Invalid operator\n");
        return FAILURE;
    }

    if (validate_number(argv[1]) == FAILURE ||
        validate_number(argv[3]) == FAILURE)
    {
        printf("Invalid number\n");
        return FAILURE;
    }

    sign1 = get_sign(argv[1]);
    sign2 = get_sign(argv[3]);

    if (convert_to_list(argv[1], &head1, &tail1) == FAILURE ||
        convert_to_list(argv[3], &head2, &tail2) == FAILURE)
    {
        printf("Memory allocation failed\n");
        return FAILURE;
    }

    cmp = compare_lists(head1, head2);

    switch (operator)
    {
        case '+':

            if (sign1 == sign2)
            {
                status = addition(&head1, &tail1,
                                  &head2, &tail2,
                                  &headR, &tailR);

                result_sign = sign1;
            }
            else
            {
                if (cmp >= 0)
                {
                    status = subtraction(&head1, &tail1,
                                         &head2, &tail2,
                                         &headR, &tailR);

                    result_sign = sign1;
                }
                else
                {
                    status = subtraction(&head2, &tail2,
                                         &head1, &tail1,
                                         &headR, &tailR);

                    result_sign = sign2;
                }
            }
            break;

        case '-':

            if (sign1 != sign2)
            {
                status = addition(&head1, &tail1,
                                  &head2, &tail2,
                                  &headR, &tailR);

                result_sign = sign1;
            }
            else
            {
                if (cmp >= 0)
                {
                    status = subtraction(&head1, &tail1,
                                         &head2, &tail2,
                                         &headR, &tailR);

                    result_sign = sign1;
                }
                else
                {
                    status = subtraction(&head2, &tail2,
                                         &head1, &tail1,
                                         &headR, &tailR);

                    result_sign = !sign1;
                }
            }
            break;

        case 'x':

            status = multiplication(&head1, &tail1,
                                    &head2, &tail2,
                                    &headR, &tailR);

            result_sign = sign1 ^ sign2;
            break;

        case '/':

            status = division(&head1, &tail1,
                              &head2, &tail2,
                              &headR, &tailR);

            result_sign = sign1 ^ sign2;
            break;
    }

    if (status == SUCCESS)
    {
        if (result_sign && !is_zero(headR))
            printf("-");

        print_list(headR);
    }

    return status;
}

//./APC.out 100 / 5  output
