// Importing libraries
#include "queueBST.h"

// Function that creates a new BST queue
QueueBST *createQueueBST()
{
    // Allocing the memory
    QueueBST *new = (QueueBST *)malloc(sizeof(QueueBST));

    // If there was an error
    if (new == NULL)
    {
        // Inform and exit
        printf("Fatal error: Failed to allocate memory for QueueBST.\n");
        exit(1);
    }

    // Putting default values in the variables
    new->size = 0;
    new->front = NULL;
    new->rear = NULL;

    // Returning the new queue created
    return new;
}

// Function that removes all nodes from the queue
void clearQueueBST(QueueBST *queue)
{
    // If the queue has nodes
    if (queue->size > 0)
    {
        // Auxiliar pointers
        QueueNodeBST *aux1, *aux2;
        aux1 = queue->front;
        aux2 = aux1->next;

        // Free all queue nodes
        while (aux2 != NULL)
        {
            free(aux1);
            aux1 = aux2;
            aux2 = aux2->next;
        }
        free(aux1);

        // Reset queue values
        queue->size = 0;
        queue->front = NULL;
        queue->rear = NULL;
    }
}

// Function that clears and destroys the queue
void destroyQueueBST(QueueBST **queuePointer)
{
    clearQueueBST(*queuePointer);
    free(*queuePointer);
    *queuePointer = NULL;
}

// Size = 0, Empty
// Size = 5, 6(F) -> 12 -> 4 -> 7 -> 2 -> NULL
// Function that shows the queue
void showQueueBST(QueueBST *queue)
{
    printf("Size = %d, ", queue->size);
    // If the queue is empty
    if (queue->size == 0)
    {
        printf("Empty\n");
    }
    // Else
    else
    {
        // Auxiliar pointer
        QueueNodeBST *aux = queue->front;
        printf("%d(F) -> ", aux->node->key);
        aux = aux->next;

        // Show the remaining nodes
        while (aux != NULL)
        {
            printf("%d -> ", aux->node->key);
            aux = aux->next;
        }
        printf("NULL\n");
    }
}

// Function that adds a BST node to the end of the queue
void enqueueQueueBST(nodeBST *node, QueueBST *queue)
{
    // Creating a new queue node
    QueueNodeBST *new = createQueueNodeBST(node, NULL);

    // If the queue is empty
    if (queue->size == 0)
    {
        queue->front = new;
    }
    // Else
    else
    {
        queue->rear->next = new;
    }

    // Updating the rear and size
    queue->rear = new;
    queue->size++;
}

// Function that removes the first node from the queue
int *dequeueQueueBST(QueueBST *queue)
{
    // If the queue is empty
    if (queue->size == 0)
    {
        printf("Cannot remove from an empty queue\n");
        return 0;
    }
    // Else
    else
    {
        // Removing the front node
        QueueNodeBST *aux = queue->front;
        queue->front = aux->next;
        free(aux);
        queue->size--;

        // If the queue became empty
        if (queue->size == 0)
        {
            queue->rear = NULL;
        }
        return 1;
    }
}

// Function that returns the first BST node in the queue
nodeBST *peekQueueBST(QueueBST *queue)
{
    // If the queue is empty
    if (queue->size == 0)
    {
        printf("Cannot get the next item from an empty queue\n");
        return 0;
    }
    // Else
    else
    {
        return queue->front->node;
    }
}