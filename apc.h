#ifndef APC_H
#define APC_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SUCCESS 0
#define FAILURE -1
#define LIST_EMPTY -2

// Doubly Linked List structure
typedef struct node
{
    struct node *prev;
    int data;
    struct node *next;

} Dlist;

// Function declarations

// Insert digit at last
int dl_insert_last(Dlist **head, Dlist **tail, int data);

// Insert digit at first
int dl_insert_first(Dlist **head, Dlist **tail, int data);

// Print list
void print_list(Dlist *head);

// Addition
int addition(Dlist **head1, Dlist **tail1,
             Dlist **head2, Dlist **tail2,
             Dlist **headR, Dlist **tailR);

// Subtraction
int subtraction(Dlist **head1, Dlist **tail1,
                Dlist **head2, Dlist **tail2,
                Dlist **headR, Dlist **tailR);

// Multiplication
int multiplication(Dlist **head1, Dlist **tail1,
                   Dlist **head2, Dlist **tail2,
                   Dlist **headR, Dlist **tailR);

// Division
int division(Dlist **head1, Dlist **tail1,
             Dlist **head2, Dlist **tail2,
             Dlist **headR, Dlist **tailR);

#endif
