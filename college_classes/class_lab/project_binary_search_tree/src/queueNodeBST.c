// Importing libraries
#include "queueNodeBST.h"

// Function that creates a new queue node
QueueNodeBST *createQueueNodeBST(nodeBST *node, QueueNodeBST *next)
{
    // Allocing the memory
    QueueNodeBST *new = (QueueNodeBST *)malloc(sizeof(QueueNodeBST));

    // If there was an error
    if (new == NULL)
    {
        // Inform and exit
        printf("Fatal error: Failed to allocate memory for QueueNodeBST.\n");
        exit(1);
    }

    // Putting the values in the variables
    new->node = node;
    new->next = next;

    // Returning the new queue node created
    return new;
}