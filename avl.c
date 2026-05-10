#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int data;
    struct Node *left;
    struct Node *right;
    int height;
} Node;

/* Utility functions */

int max(int a, int b) {
    if(a>b) return a;
    else if(b>a) return b;
    else return 0;
}

int height(Node *node) {
   if(node)
    
   return node->height;
}

//fopr height of the given node

Node* createNode(int data) {
    Node* node = (Node*)malloc(sizeof(Node));
    node->data=data;
    
    node->left=NULL;
    node->right=NULL;
    node->height=0;
    return node;
}

/* Rotations */

Node* rightRotate(Node* y) {
Node* x=y->left;
y->left=x->right;
x->right=y;
x->height=max(height(x->left),height(x->right))+1;
y->height=max(height(y->left),height(y->right))+1;
return x;
    
}

Node* leftRotate(Node* x) {
Node* y=x->right;
x->right=y->left;
y->left=x;
x->height=max(height(x->left),height(x->right))+1;
y->height=max(height(y->right),height(y->left))+1;
return y;
    
}

// Node* doubleLeft(Node* z){
//     z->left=rightRotate(z->left);
//     return leftRotate(z);
// }

// Node* doubleRight(Node* z){
//     z->right=leftRotate(z->right);
//     return rightRotate(z);
// }

//Function to get balance factor
int getBalance(Node* node) {
   return abs(height(node->left)-height(node->right));  
}

/* Insert with AVL balancing */

Node* insert(Node* root, int key) {
    //printf("hi");
    if(!root){
        // root=(Node*)malloc(sizeof(Node));
        // if(!root)
        // {printf("error");}
        // else
        // {
           root=createNode(key);
        }
    //}
    else if(key<root->data)
    {
        root->left=insert(root->left,key);
        if(getBalance(root)==2){
            if(key<root->left->data)
            root=rightRotate(root);
            else
           { root->left=leftRotate(root->left);
            root=rightRotate(root);
        }
        }
        
    }
    else if(key>root->data)
    {
        root->right=insert(root->right,key);
        if(getBalance(root)==2)
        {
            if(key>root->right->data)
            root=leftRotate(root);
            else
         {   root->right=rightRotate(root->right);
            root=leftRotate(root);
        }
        }
    }
    
    else if(root->data==key)
    {printf("Error: Node already exists.\n");}
    
    root->height=max(height(root->left),height(root->right))+1;
    return root;
    
}

/* Inorder traversal */

void inorder(Node* root) {
   if(root){
    inorder(root->left);
    printf("%d ", root->data);
    inorder(root->right);
   }
}

/* Find predecessor and successor */

void findPreSuc(Node* root, int key, Node** pre, Node** suc) {

    Node* temp=root;
    while(temp!=NULL && temp->data!=key)
    {
        if(temp->data>key) temp=temp->right;
        if(temp->data<key) temp=temp->left;
    }
    Node* p=temp->left, *s=temp->right;
    while(p!=NULL && p->right!=NULL) p=p->right;
    while(s!=NULL && s->left!=NULL) s=s->left;
    *pre=p;
    *suc=s;
    
}

int main() {

    Node* root = NULL;
    int choice, value, h;
    Node *pre = NULL, *suc = NULL;

    while(1) {

        printf("\n--- AVL Tree Menu ---\n");
        printf("1. Insert Node\n");
        printf("2. Display Inorder Traversal\n");
        printf("3. Find Height of AVL Tree\n");
        printf("4. Find Predecessor and Successor\n");
        printf("5. Exit\n");

        printf("Enter choice: ");
        scanf("%d", &choice);

        switch(choice) {

            case 1:
                printf("Enter value: ");
                scanf("%d", &value);
                // if(root==NULL)
                // root=createNode(value);
                // else
                // root=insert(root,value);
                 root=insert(root,value);
                break;

            case 2:
                printf("Inorder Traversal: ");
                inorder(root);
                printf("\n");
                break;

            case 3:
                if(root==NULL)
                printf("No tree is present.\n");
                else
                printf("Height of AVL Tree: %d\n", root->height);
                break;

            case 4:
                printf("Enter key: ");
                scanf("%d", &value);
                findPreSuc(root,value,&pre,&suc);
                if(!pre)
                printf("Predecessor does not exist.\n");
                else
                printf("Predecessor: %d\n", pre->data);
                if(!suc)
                printf("Successor does not exist.\n");
                else
                printf("Successor: %d\n", suc->data);
                
                break;

            case 5:
                exit(0);

            default:
                printf("Invalid choice.\n");
        }
    }

    return 0;
}


