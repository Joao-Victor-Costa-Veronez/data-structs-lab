/*
DATE: 11/11/2026
*/

#include "treeBST.h"

int main()
{
    BST *tree1 = createTreeBST();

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


    nodeBST *response = searchBST(25, tree1);

    if (response == NULL)
    {
        printf("Didn't find %d or the BST is empty\n", 25);
    }
    else
    {
        printf("Found %d in BST\n", response->key);
    }

    drawBST(tree1, "BST-Graphic-Before.png");

    response = searchBST(25, tree1);
    if (response == NULL)
    {
        printf("Didn't find %d or the BST is empty\n", 25);
    }
    else
    {
        printf("Found %d in BST\n", response->key);
    }

    printf("Removed: %d\n", removeCopyBST(45, tree1));

    drawBST(tree1, "BST-Graphic-After.png");

    destroyBST(&tree1);

    return 0;
}