#include <stdio.h>
#include <stdlib.h>
#include "queue.h"

/* ---------- primitives ---------- */

/* An empty queue is simply a NULL pointer. */
queue createQueue(void)
{
    return NULL;
}

int isEmptyQueue(queue q)
{
    return q == NULL;
}

/* Allocates a new node holding x and attaches it at the tail.
   Returns the head of the queue (unchanged unless q was empty). */
queue enqueue(queue q, Download x)
{
    queue node, last;

    node = (queue)malloc(sizeof(QueueNode));
    if (node == NULL) {
        printf("Allocation error\n");
        exit(1);
    }
    node->value = x;
    node->next = NULL;

    if (isEmptyQueue(q))
        return node;            // the new node is the only element

    last = q;
    while (last->next != NULL)  // walk to the tail
        last = last->next;
    last->next = node;
    return q;
}

/* Removes (and frees) the head node. Returns the new head. */
queue dequeue(queue q)
{
    queue removed;
    if (isEmptyQueue(q)) {
        printf("Error: the queue is empty\n");
        exit(1);
    }
    removed = q;
    q = q->next;
    free(removed);
    return q;
}

/* Returns a copy of the first download without removing it. */
Download frontQueue(queue q)
{
    if (isEmptyQueue(q)) {
        printf("Error: the queue is empty\n");
        exit(1);
    }
    return q->value;
}

/* ---------- helpers ---------- */

/* Displays the queue from first to last.
   Walks with a local pointer: nothing is dequeued or freed. */
void displayQueue(queue q)
{
    queue p;
    if (isEmptyQueue(q)) {
        printf("  (empty)\n");
        return;
    }
    for (p = q; p != NULL; p = p->next) {
        printf("  ");
        displayDownload(p->value);
    }
}

int queueSize(queue q)
{
    int n = 0;
    queue p;
    for (p = q; p != NULL; p = p->next)
        n++;
    return n;
}

int totalSizeMB(queue q)
{
    int total = 0;
    queue p;
    for (p = q; p != NULL; p = p->next)
        total += p->value.sizeMB;
    return total;
}

/* Dequeues (and frees) every node. Always returns NULL (empty queue). */
queue clearQueue(queue q)
{
    while (!isEmptyQueue(q))
        q = dequeue(q);
    return q;
}
