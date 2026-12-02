// Importing libraries
#include "treeBST.h"
#include "queueBST.h"

// Function that creates a new BST
BST *createTreeBST()
{
    // Allocing the memory
    BST *new = (BST *)malloc(sizeof(BST));

    // If there was an error
    if (new == NULL)
    {
        // Inform and exit
        printf("Fatal error: Failed to allocate memory to BST.\n");
        exit(1);
    }
    // Putting default values in the variables
    new->root = NULL;
    new->nodesQuantity = 0;

    // Returning the new tree created
    return new;
}

// Function that inserts a value in the BST
void insertBST(int key, BST *BSTPoint)
{
    // Creating a new node
    nodeBST *new = createNodeBST(key, NULL, NULL);

    // If the BST it's empty
    if (BSTPoint->nodesQuantity == 0)
    {
        // Make the new node the BST's root
        BSTPoint->root = new;
    }
    // Else
    else
    {
        // Declaring auxiliar pointers
        nodeBST *aux = BSTPoint->root;
        nodeBST *auxFather = NULL;

        // While aux is different NULL
        while (aux != NULL)
        {
            // Aux father goes to aux
            auxFather = aux;

            // If the key is lower than the node
            if (key < aux->key)
            {
                // Go to the left child
                aux = aux->leftChild;
            }
            // Else if, the key is greater than the node
            else if (key > aux->key)
            {
                // Go to the right child
                aux = aux->rightChild;
            }
            // Else
            else
            {
                // Inform that the user can't use a key that is already in the BST
                printf("It's not allowed to insert values that are already in the tree.\n");
                exit(1);
            }
        }

        // If the key is lower than the node
        if (key < auxFather->key)
        {
            // The new node goes to the left
            auxFather->leftChild = new;
        }
        // Else
        else
        {
            // The new node goes to the right
            auxFather->rightChild = new;
        }
    }

    // Increasing the quantity
    BSTPoint->nodesQuantity++;
}

// Function that visits a node in the BST
void visitBST(nodeBST *node)
{
    // Show the node
    printf("%d, ", node->key);
}

// Function that shows a BST in the Pre-Order way
void preRecOrderBST(BST *BSTPoint)
{
    // Recursive
    preAuxRecOrderBST(BSTPoint->root);
}

void preAuxRecOrderBST(nodeBST *nodePoint)
{
    // Visit the left and right subtrees recursively
    if (nodePoint != NULL)
    {
        visitBST(nodePoint);
        preAuxRecOrderBST(nodePoint->leftChild);
        preAuxRecOrderBST(nodePoint->rightChild);
    }
}

// Function that shows a BST in the In-Order way
void inRecOrderBST(BST *BSTPoint)
{
    inAuxRecOrderBST(BSTPoint->root);
}

void inAuxRecOrderBST(nodeBST *nodePoint)
{
    // Visit the left subtree, the node, and the right subtree recursively
    if (nodePoint != NULL)
    {
        inAuxRecOrderBST(nodePoint->leftChild);
        visitBST(nodePoint);
        inAuxRecOrderBST(nodePoint->rightChild);
    }
}

// Function that shows a BST in the Post-Order way
void posRecOrderBST(BST *BSTPoint)
{
    posAuxRecOrderBST(BSTPoint->root);
}

void posAuxRecOrderBST(nodeBST *nodePoint)
{
    // Visit the left and right subtrees before the node
    if (nodePoint != NULL)
    {
        posAuxRecOrderBST(nodePoint->leftChild);
        posAuxRecOrderBST(nodePoint->rightChild);
        visitBST(nodePoint);
    }
}

// Function that shows a BST in the Width-Order way
void widthBST(BST *nodePoint)
{
    // If the BST is empty
    if (nodePoint->nodesQuantity == 0)
    {
        printf("Empty BST");
    }
    // Else
    else
    {
        // Creating and initializing the auxiliary queue
        QueueBST *queue = createQueueBST();
        enqueueQueueBST(nodePoint->root, queue);

        // Visit nodes level by level
        while (queue->size > 0)
        {
            nodeBST *node = peekQueueBST(queue);
            dequeueQueueBST(queue);
            visitBST(node);

            // Add the left child to the queue
            if (node->leftChild != NULL)
            {
                enqueueQueueBST(node->leftChild, queue);
            }

            // Add the right child to the queue
            if (node->rightChild != NULL)
            {
                enqueueQueueBST(node->rightChild, queue);
            }
        }

        // Destroying the auxiliary queue
        destroyQueueBST(&queue);
    }
}

// Function that searches for a key in the BST
nodeBST *searchBST(int key, BST *BSTPoint)
{
    // If the BST is empty
    if (BSTPoint->nodesQuantity == 0)
    {
        printf("It's impossible to search a key in an empty BST\n");
        return NULL;
    }

    // Auxiliar pointer
    nodeBST *auxPoint = BSTPoint->root;

    // Follow the left or right branch until finding the key
    while (auxPoint != NULL && auxPoint->key != key)
    {
        if (key < auxPoint->key)
        {
            auxPoint = auxPoint->leftChild;
        }
        else
        {
            auxPoint = auxPoint->rightChild;
        }
    }

    return auxPoint;
}

// Function that searches for a key and keeps its father
nodeBST *searchWithFatherBST(int key, BST *BSTPoint, nodeBST **fatherPointPoint)
{
    // Initialize the father pointer
    *fatherPointPoint = NULL;

    // If the BST is empty
    if (BSTPoint->nodesQuantity == 0)
    {
        printf("It's impossible to search a key in an empty BST\n");
        return NULL;
    }

    // Auxiliar pointer
    nodeBST *auxPoint = BSTPoint->root;

    // Follow the left or right branch and keep the current father
    while (auxPoint != NULL && auxPoint->key != key)
    {
        if (key < auxPoint->key)
        {
            *fatherPointPoint = auxPoint;
            auxPoint = auxPoint->leftChild;
        }
        else
        {
            *fatherPointPoint = auxPoint;
            auxPoint = auxPoint->rightChild;
        }
    }

    return auxPoint;
}

// Function that removes all nodes from the BST
void cleansUpBST(BST *BSTPoint)
{
    // If the BST has nodes
    if (BSTPoint->nodesQuantity != 0)
    {
        cleansUpRecBST(BSTPoint->root);

        // Reset BST values
        BSTPoint->nodesQuantity = 0;
        BSTPoint->root = NULL;
    }
}

// Recursive function that removes all nodes in a subtree
void cleansUpRecBST(nodeBST *nodePoint)
{
    // Remove the children before the current node
    if (nodePoint != NULL)
    {
        cleansUpRecBST(nodePoint->leftChild);
        cleansUpRecBST(nodePoint->rightChild);
        free(nodePoint);
    }
}

// Function that cleans and destroys the BST
void destroyBST(BST **BSTPointPoint)
{
    cleansUpBST(*BSTPointPoint);
    free(*BSTPointPoint);
    *BSTPointPoint = NULL;
}

// Function that returns the predecessor of a node
nodeBST *predecessorBST(nodeBST *nodeBSTPoint)
{
    // If there is a left child
    if (nodeBSTPoint->leftChild != NULL)
    {
        nodeBSTPoint = nodeBSTPoint->leftChild;

        // The predecessor is the greatest node in the left subtree
        while (nodeBSTPoint->rightChild != NULL)
        {
            nodeBSTPoint = nodeBSTPoint->rightChild;
        }
    }

    return nodeBSTPoint;
}

// Function that returns the predecessor and keeps its father
nodeBST *predecessorWithFatherBST(nodeBST *nodeBSTPoint, nodeBST **fatherPointPoint)
{
    // Initialize the father pointer
    *fatherPointPoint = NULL;

    // If there is a left child
    if (nodeBSTPoint->leftChild != NULL)
    {
        *fatherPointPoint = nodeBSTPoint;
        nodeBSTPoint = nodeBSTPoint->leftChild;

        // The predecessor is the greatest node in the left subtree
        while (nodeBSTPoint->rightChild != NULL)
        {
            *fatherPointPoint = nodeBSTPoint;
            nodeBSTPoint = nodeBSTPoint->rightChild;
        }
    }

    return nodeBSTPoint;
}

// Function that returns the successor of a node
nodeBST *successorBST(nodeBST *nodeBSTPoint)
{
    // If there is a right child
    if (nodeBSTPoint->rightChild != NULL)
    {
        nodeBSTPoint = nodeBSTPoint->rightChild;

        // The successor is the smallest node in the right subtree
        while (nodeBSTPoint->leftChild != NULL)
        {
            nodeBSTPoint = nodeBSTPoint->leftChild;
        }
    }

    return nodeBSTPoint;
}

// Function that returns the successor and keeps its father
nodeBST *successorWithFatherBST(nodeBST *nodeBSTPoint, nodeBST **fatherPointPoint)
{
    // Initialize the father pointer
    *fatherPointPoint = NULL;

    // If there is a right child
    if (nodeBSTPoint->rightChild != NULL)
    {
        *fatherPointPoint = nodeBSTPoint;
        nodeBSTPoint = nodeBSTPoint->rightChild;

        // The successor is the smallest node in the right subtree
        while (nodeBSTPoint->leftChild != NULL)
        {
            *fatherPointPoint = nodeBSTPoint;
            nodeBSTPoint = nodeBSTPoint->leftChild;
        }
    }

    return nodeBSTPoint;
}

// Function that removes a node using the fusion method
int removeFusionBST(int key, BST *BSTPoint)
{
    // If the BST is empty
    if (BSTPoint->nodesQuantity == 0)
    {
        printf("It's impossible to remove a node from an empty BST\n");
        return 0;
    }

    // Searching for the node and its father
    nodeBST *father;
    nodeBST *auxPoint = searchWithFatherBST(key, BSTPoint, &father);

    // If the key was not found
    if (auxPoint == NULL)
    {
        printf("Key wasn't found in BST\n");
        return 0;
    }

    // If the node has no children
    if (auxPoint->leftChild == NULL && auxPoint->rightChild == NULL)
    {
        if (auxPoint == BSTPoint->root)
        {
            BSTPoint->root = NULL;
        }
        else if (father->leftChild == auxPoint)
        {
            father->leftChild = NULL;
        }
        else
        {
            father->rightChild = NULL;
        }
    }
    // Else if the node has only a left child
    else if (auxPoint->leftChild != NULL && auxPoint->rightChild == NULL)
    {
        if (auxPoint == BSTPoint->root)
        {
            BSTPoint->root = auxPoint->leftChild;
        }
        else
        {
            father->rightChild = auxPoint->leftChild;
        }
    }

    // Else if the node has only a right child
    else if (auxPoint->leftChild == NULL && auxPoint->rightChild != NULL)
    {
        if (auxPoint == BSTPoint->root)
        {
            BSTPoint->root = auxPoint->rightChild;
        }
        else
        {
            father->leftChild = auxPoint->rightChild;
        }
    }
    // Else
    else
    {
        // Finding the predecessor
        nodeBST *predecessor = predecessorBST(auxPoint);

        // Updating the root or its father
        if (auxPoint == BSTPoint->root)
        {
            BSTPoint->root = auxPoint->leftChild;
        }
        else
        {
            if (father->leftChild == auxPoint)
            {
                father->leftChild = auxPoint->leftChild;
            }
            else
            {
                father->rightChild = auxPoint->leftChild;
            }
        }

        // Joining the right subtree to the predecessor
        predecessor->rightChild = auxPoint->rightChild;
        auxPoint->rightChild = NULL;
    }

    // Releasing the removed node
    free(auxPoint);

    // Decreasing the node quantity
    BSTPoint->nodesQuantity--;

    return 1;
}

// Function that removes a node using the copy method
int removeCopyBST(int key, BST *BSTPoint)
{
    // If the BST is empty
    if (BSTPoint->nodesQuantity == 0)
    {
        printf("It's impossible to remove a node from an empty BST\n");
        return 0;
    }

    // Searching for the node and its father
    nodeBST *auxPointFather;
    nodeBST *auxPoint = searchWithFatherBST(key, BSTPoint, &auxPointFather);

    // If the key was not found
    if (auxPoint == NULL)
    {
        printf("Key wasn't found in BST\n");
        return 0;
    }

    // Finding the predecessor and its father
    nodeBST *predecessorFather;
    nodeBST *predecessor = predecessorWithFatherBST(auxPoint, &predecessorFather);

    // If the node has two children
    if (auxPoint->leftChild != NULL && auxPoint->rightChild != NULL)
    {
        auxPoint->key = predecessor->key;
        predecessorFather->rightChild = NULL;
    }
    // Else if the node has only a left child
    else if (auxPoint->leftChild != NULL && auxPoint->rightChild == NULL)
    {
        if (auxPoint == BSTPoint->root)
        {
            BSTPoint->root = auxPoint->leftChild;
        }
        else
        {
            auxPointFather->rightChild = auxPoint->leftChild;
        }
    }
    // Else if the node has only a right child
    else if (auxPoint->leftChild == NULL && auxPoint->rightChild != NULL)
    {
        if (auxPoint == BSTPoint->root)
        {
            BSTPoint->root = auxPoint->rightChild;
        }
        else
        {
            auxPointFather->leftChild = auxPoint->rightChild;
        }
    }
    // Else
    else
    {
        if (auxPoint == BSTPoint->root)
        {
            BSTPoint->root = NULL;
        }
        else if (auxPointFather->leftChild == auxPoint)
        {
            auxPointFather->leftChild = NULL;
        }
        else
        {
            auxPointFather->rightChild = NULL;
        }
    }

    // Releasing the predecessor
    free(predecessor);

    // Decreasing the node quantity
    BSTPoint->nodesQuantity--;

    return 1;
}

void _writeDotNodes(nodeBST *node, FILE *file, int *nullCount)
{
    if (node == NULL)
    {
        return;
    }

    // If there is a left child
    if (node->leftChild != NULL)
    {
        fprintf(file, "    %d -> %d;\n", node->key, node->leftChild->key);
        _writeDotNodes(node->leftChild, file, nullCount);
    }
    else if (node->rightChild != NULL)
    {
        // If there is no left child but there is a right child, create an invisible
        // null node to keep the Graphviz alignment correct.
        fprintf(file, "    null%d [shape=point];\n", *nullCount);
        fprintf(file, "    %d -> null%d;\n", node->key, *nullCount);
        (*nullCount)++;
    }

    // If there is a right child
    if (node->rightChild != NULL)
    {
        fprintf(file, "    %d -> %d;\n", node->key, node->rightChild->key);
        _writeDotNodes(node->rightChild, file, nullCount);
    }
    else if (node->leftChild != NULL)
    {
        // If there is no right child but there is a left child, create an invisible null node.
        fprintf(file, "    null%d [shape=point];\n", *nullCount);
        fprintf(file, "    %d -> null%d;\n", node->key, *nullCount);
        (*nullCount)++;
    }
}

void drawBST(BST *BSTPoint, const char *outputFileName)
{
    if (BSTPoint == NULL || BSTPoint->root == NULL)
    {
        printf("The BST is empty. No image was generated.\n");
        return;
    }

    FILE *file = fopen("tree_temp.dot", "w");
    if (file == NULL)
    {
        printf("Error: Could not create the temporary .dot file.\n");
        return;
    }

    // Graphviz header
    fprintf(file, "digraph BST {\n");
    fprintf(file, "    node [shape=circle, fontname=\"Arial\"];\n");

    // If the root is the only node
    if (BSTPoint->root->leftChild == NULL && BSTPoint->root->rightChild == NULL)
    {
        fprintf(file, "    %d;\n", BSTPoint->root->key);
    }
    else
    {
        int nullCount = 0;
        _writeDotNodes(BSTPoint->root, file, &nullCount);
    }

    fprintf(file, "}\n");
    fclose(file);

    // Build the terminal command to compile the .dot file into .png
    char command[256];
    sprintf(command, "dot -Tpng tree_temp.dot -o %s", outputFileName);

    // Execute the command
    int result = system(command);

    if (result == 0)
    {
        printf("Image generated successfully: %s\n", outputFileName);
    }
    else
    {
        printf("Error generating image. Is Graphviz installed?\n");
    }

    // Optional: remove the temporary text file
    // remove("tree_temp.dot");
}