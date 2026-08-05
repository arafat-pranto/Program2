#include <stdio.h>
#include <stdlib.h>

struct node
{
    int data;
    struct node *left;
    struct node *right;
};

struct node *createNode(int data)
{
    struct node *newNode = (struct node *)malloc(sizeof(struct node));
    newNode->data = data;
    newNode->left = NULL;
    newNode->right = NULL;

    return newNode;
}
struct node *insert(struct node *root, int data)
{
    if (root == NULL)
    {
        root = createNode(data);
    }
    else if (data < root->data)
    {
        root->left = insert(root->left, data);
    }
    else if (data > root->data)
    {
        root->right = insert(root->right, data);
    }
    return root;
}

void printTree(struct node* root)
{
    if(root!=NULL)
    {
        printTree(root->left);
        printf("%d ",root->data);
        printTree(root->right);   
    }
}

void search(struct node *root, int data)
{
    if (root == NULL)
    {
        printf("%d Data not found\n", data);
    }
    else if (root->data == data)
    {
        printf("%d Data found\n", data);
    }
    else if (data < root->data)
    {
        search(root->left, data);
    }
    else if (data > root->data)
    {
        search(root->right, data);
    }
}
int main()
{
    struct node *root = NULL;
    root = insert(root, 20);
    root = insert(root, 25);
    root = insert(root, 15);
    root = insert(root, 7);
    root = insert(root, 40);
    root = insert(root, 45);
    root = insert(root, 27);
    root = insert(root, 50);
    root = insert(root, 90);
    root = insert(root, 31);

    printTree(root);
    printf("\n");
    search(root, 90);
    search(root, 100);

    return 0;
}