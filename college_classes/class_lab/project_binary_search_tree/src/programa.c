/*
DATE: 11/11/2026
*/

// Importing libraries
#include "treeBST.h"

int main()
{
    // Creating the BST
    BST *tree1 = createTreeBST();

    // Inserting values in the BST
    insertBST(45, tree1);
    insertBST(25, tree1);
    insertBST(65, tree1);
    insertBST(15, tree1);
    insertBST(35, tree1);
    insertBST(55, tree1);
    insertBST(75, tree1);
    insertBST(10, tree1);
    insertBST(20, tree1);
    insertBST(30, tree1);
    insertBST(40, tree1);
    insertBST(50, tree1);
    insertBST(60, tree1);
    insertBST(70, tree1);
    insertBST(80, tree1);
    // Searching for a key in the BST
    nodeBST *response = searchBST(25, tree1);

    // If the key was not found
    if (response == NULL)
    {
        printf("Didn't find %d or the BST is empty\n", 25);
    }
    // Else
    else
    {
        printf("Found %d in BST\n", response->key);
    }

    // Drawing the BST before the removal
    drawBST(tree1, "BST-Graphic-Before.png");

    // Searching for the key again
    response = searchBST(25, tree1);

    // If the key was not found
    if (response == NULL)
    {
        printf("Didn't find %d or the BST is empty\n", 25);
    }
    // Else
    else
    {
        printf("Found %d in BST\n", response->key);
    }

    // Removing a key using copy removal
    printf("Removed: %d\n", removeCopyBST(45, tree1));

    // Drawing the BST after the removal
    drawBST(tree1, "BST-Graphic-After.png");

    // Releasing the BST memory
    destroyBST(&tree1);

    return 0;
}