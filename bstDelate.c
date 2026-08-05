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
void printTree(struct node *root)
{
    if (root != NULL)
    {
        printf("%d ", root->data);
        printTree(root->left);
        printTree(root->right);
    }
}
struct node *findmin(struct node *root)
{
    while (root->left != NULL)
    {
        root = root->left;
    }
    return root;
}

struct node * delateNode(struct node *root, int data)
{
    if (root == NULL)
    {
        return root;
    }
    else if (data < root->data)
    {
        root->left = delateNode(root->left, data);
    }
    else if (data > root->data)
    {
        root->right = delateNode(root->right, data);
    }
    else
    {
        if (root->left == NULL && root->right == NULL)
        {
            free(root);
            return NULL;
        }

        struct node *temp = findmin(root->right);
        root->data = temp->data;
        root->right = delateNode(root->right, temp->data);
    }
    return root;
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

    printf("Print Tree before delate\n");
    printTree(root);
    printf("\n");

   root = delateNode(root, 25);
    printf("Print Tree after dealate\n");
    printTree(root);

    return 0;
}