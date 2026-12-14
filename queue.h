#ifndef QUEUE_H_INCLUDED
#define QUEUE_H_INCLUDED
#include "types.h"

typedef struct QueueNode {
    Download value;
    struct QueueNode *next;
} QueueNode;

typedef QueueNode *queue;   // pointer to the head (first element)

/* primitives (names imposed by the PDF) */
queue    createQueue(void);
int      isEmptyQueue(queue q);
queue    enqueue(queue q, Download x);
queue    dequeue(queue q);
Download frontQueue(queue q);

/* helpers */
void  displayQueue(queue q);   // walk with a pointer, do NOT dequeue
int   queueSize(queue q);
int   totalSizeMB(queue q);    // total volume of pending downloads
queue clearQueue(queue q);     // dequeues everything, returns NULL
Download backQueue(queue q);   // last download, without removing it
queue removeLast(queue q);     // removes (and frees) the last download

#endif // QUEUE_H_INCLUDED
