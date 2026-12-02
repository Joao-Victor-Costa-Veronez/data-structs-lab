#ifndef NODEBST_H
#define NODEBST_H 1

// Importing libraries
#include <stdlib.h>
#include <stdio.h>

// Declaring structs
typedef struct nodeBST
{
    int key;                         // Value stored in the node
    struct nodeBST *leftChild;       // Pointer to the left child
    struct nodeBST *rightChild;      // Pointer to the right child
} nodeBST;

// Declaring functions
nodeBST *createNodeBST(int key, nodeBST *leftChild, nodeBST *rightChild);

#endif