#ifndef STACK_H_INCLUDED
#define STACK_H_INCLUDED
#include "types.h"
typedef struct StackNode {
    Page value;
    struct StackNode *next;
} StackNode;

typedef StackNode *stack;

/* primitives (names imposed by the PDF) */
stack createStack(void);
int   isEmptyStack(stack s);
stack push(stack s, Page x);
stack pop(stack s);
Page  topStack(stack s);

/* helpers */
void  displayStack(stack s);   // walk with a pointer, do NOT pop
int   stackSize(stack s);
stack clearStack(stack s);     // pops everything, returns NULL

#endif // STACK_H_INCLUDED
