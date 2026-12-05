#include <stdio.h>
#include <stdlib.h>
#include "stack.h"

/* ---------- primitives ---------- */

/* An empty stack is simply a NULL pointer. */
stack createStack(void)
{
    return NULL;
}

int isEmptyStack(stack s)
{
    return s == NULL;
}

/* Allocates a new node holding x and puts it on top of s.
   Returns the new top of the stack. */
stack push(stack s, Page x)
{
    stack node = (stack)malloc(sizeof(StackNode));
    if (node == NULL) {
        printf("Allocation error\n");
        exit(1);
    }
    node->value = x;
    node->next = s;
    return node;
}

/* Removes (and frees) the top node. Returns the new top. */
stack pop(stack s)
{
    stack removed;
    if (isEmptyStack(s)) {
        printf("Error: the stack is empty\n");
        exit(1);
    }
    removed = s;
    s = s->next;
    free(removed);
    return s;
}

/* Returns a copy of the top page without removing it. */
Page topStack(stack s)
{
    if (isEmptyStack(s)) {
        printf("Error: the stack is empty\n");
        exit(1);
    }
    return s->value;
}

/* ---------- helpers ---------- */

/* Displays the stack from top to bottom.
   Walks with a local pointer: nothing is popped or freed. */
void displayStack(stack s)
{
    stack p;
    if (isEmptyStack(s)) {
        printf("  (empty)\n");
        return;
    }
    for (p = s; p != NULL; p = p->next) {
        printf("  ");
        displayPage(p->value);
    }
}

int stackSize(stack s)
{
    int n = 0;
    stack p;
    for (p = s; p != NULL; p = p->next)
        n++;
    return n;
}

/* Pops (and frees) every node. Always returns NULL (empty stack). */
stack clearStack(stack s)
{
    while (!isEmptyStack(s))
        s = pop(s);
    return s;
}
