#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int data;
    struct Node *left;
    struct Node *right;
} Node;


Node *createNode(int data) {
    Node *newNode=malloc(sizeof(Node));

    if (newNode==NULL)
    {
        return NULL;
    }
    newNode->data = data;
    newNode->left = NULL;
    newNode->right = NULL;

    return newNode;
}

Node *insert(Node *root, int data) {
    if (root==NULL)
    {
        return createNode(data);
    }
    if (data <=root->data) {
        root->left=insert(root->left,data);
    } else {
        root->right=insert(root->right,data);
    }

    return root;
}

void inorder(Node *root) {
    if (root==NULL)
    {
        return;
    }
    inorder(root->left);
    printf("%d ", root->data);
    inorder(root->right);
}

void preorder(Node *root) {
    if (root==NULL)
    {
        return;
    }
    printf("%d ", root->data);
    preorder(root->left);
    preorder(root->right);
}

void postorder(Node *root) {
    if (root==NULL) return;

    postorder(root->left);
    postorder(root->right);
    printf("%d ", root->data);
}
void Max(Node *root)
{
    while(root->right!=NULL)
    {
        root=root->right;
    }
    printf("Maximum: %d",root->data);
}
void Min(Node *root)
{
    while(root->left!=NULL)
    {
        root=root->left;
    }
    printf("Minimum: %d",root->data);
}

int Height(Node *root) {

    if (root==NULL)
    {
        return -1;
    }
    int leftdeep=Height(root->left);
    int rightdeep=Height(root->right);

    if (leftdeep>rightdeep) {
        return leftdeep+1;
    }
    return rightdeep+1;
}
int Leaf(Node *root)
{

    if(root==NULL)
    {
        return 0;
    }

    if(root->left==NULL && root->right==NULL)
    {
        return 1;
    }
    int count1=Leaf(root->left);
    int count2=Leaf(root->right);

    return count1+count2;
}

int main() {
    FILE *file = fopen("bst.txt", "r");

    int vertexCount, value;
    fscanf(file, "%d", &vertexCount);

    Node *root = NULL;

    for (int i = 0; i < vertexCount; ++i) {
        fscanf(file, "%d", &value);
        root = insert(root, value);

    }

    printf("Inorder: ");
    inorder(root);
    printf("\nPreorder: ");
    preorder(root);
    printf("\nPostorder: ");
    postorder(root);
    printf("\n");

    Min(root);
    printf("\n");
    Max(root);

    printf("\nHeight: %d\n", Height(root));
    int count=Leaf(root);
    printf("Leaf Nodes: %d\n",count);

    return 0;
}
