#ifndef QUEUENODEBST_H
#define QUEUENODEBST_H 1

// Importing libraries
#include <stdlib.h>
#include <stdio.h>
#include "nodeBST.h"

// Declaring structs
typedef struct queueNodeBST
{
    nodeBST *node;                   // BST node stored in the queue
    struct queueNodeBST *next;       // Pointer to the next queue node
} QueueNodeBST;

// Declaring functions
QueueNodeBST *createQueueNodeBST(nodeBST *node, QueueNodeBST *next);

#endif