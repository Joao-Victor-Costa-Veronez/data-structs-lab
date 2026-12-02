#ifndef QUEUEBST_H
#define QUEUEBST_H 1

// Importing libraries
#include "queueNodeBST.h"

// Declaring structs
typedef struct queueBST
{
    QueueNodeBST *front;             // First node in the queue
    QueueNodeBST *rear;              // Last node in the queue
    int size;                        // Number of nodes in the queue
} QueueBST;

// Declaring functions
QueueBST *createQueueBST();
void clearQueueBST(QueueBST *queue);
void destroyQueueBST(QueueBST **queuePointer);
void showQueueBST(QueueBST *queue);

void enqueueQueueBST(nodeBST *node, QueueBST *queue);
int *dequeueQueueBST(QueueBST *queue);
nodeBST *peekQueueBST(QueueBST *queue);

#endif