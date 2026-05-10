#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int data;
    struct Node *left, *right;
} Node;

/* Create node */
//Keep this function as is
Node* createNode(int data) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = data;
    newNode->left = newNode->right = NULL;
    return newNode;
}

/* Insert node */
Node* insert(Node* root, int data) {
Node* newNode=createNode(data);
if(root==NULL){   printf("Node inserted.\n"); return newNode;}
if(1)
{
if(data<root->data)
root->left=insert(root->left,data);
else if(data>root->data)
root->right=insert(root->right,data);
//return root;

   // printf("Node inserted.\n");
    return root;
}
else{
    printf("Error: Node already exists.\n");
    return root;
}
}


/* Find minimum node */
Node* findMin(Node* root) {
    if(root==NULL) return root;
    while(root->left!=NULL)
    {
        root=root->left;
    }
    return root;
}

/* Delete node */
Node* deleteNode(Node* root, int key) {
if(root==NULL) return root;
if(key<root->data)
root->left=deleteNode(root->left,key);
else if(key>root->data)
root->right=deleteNode(root->right,key);

else{
    if(root->left==NULL && root->right==NULL)
    free(root);
    return NULL;
    if(root->left==NULL)
    {
        Node* temp=root->right;
        free(root);
        return temp;
    }
    if(root->right==NULL)
    {
        Node* temp=root->left;
        free(root);
        return temp;
    }

    else{
        Node* temp=findMin(root->right);
        root->data=temp->data;
        root->right=deleteNode(root->right,temp->data);

    }

}

return root;


// else{
//     printf("Node not found.\n");
//     return root;
    
}

/* Inorder traversal */
void inorder(Node* root) {
  if(root)
  {
      inorder(root->left);
      printf("%d ", root->data);
      inorder(root->right);
  }
}

/* Height of BST */
int height(Node* root) {
if(root==NULL) return -1;
if(root->left==NULL && root->right==NULL) return 0;
int left=height(root->left);
int right=height(root->right);
return (left>right)?left+1:right+1;
   
}
void inorder1(Node* root,int arr[],int *i) {
  //int *arr[100];
  if(root==NULL) return;
    if(root)
  {
      inorder1(root->left,arr,i);
      arr[(*i)++]=root->data;
      inorder1(root->right,arr,i);
  }
 // return arr;
}
/* kth largest element */
int kthLargest(Node* root, int k) {
int arr[100];
int i=0;
inorder1(root,arr,&i);

if(k<=0 || k>i) return -1;
else return arr[i-k];

    
}

/* Depth of node */
int findDepth(Node* root, int key, int depth) {
if(root==NULL) return -1;
if(root->data==key) return depth;
if(key<root->data)
return findDepth(root->left,key,depth+1);
else return findDepth(root->right,key,depth+1);

    
}

/* Lowest Common Ancestor */
Node* LCA(Node* root, int n1, int n2) {
if((n1<root->data && n2>root->data) || (n1>root->data && n2<root->data)) return root;
if(n1<root->data && n2<root->data) return LCA(root->left,n1,n2);
else return LCA(root->right,n1,n2);
    
}

/* Distance from root to node */
int distanceFromNode(Node* root, int key) {
if(root==NULL) return -1;
if(root->data==key) return 0;
int k=0;
while(root!=NULL && root->data!=key){
if(key<root->data)
{
    root=root->left;
    k++;
}
else if(key>root->data)
{
    root=root->right;
    k++;
}
}
if(root==NULL) return -1;
else return k;
}




/* Distance between two nodes */
int distanceBetweenNodes(Node* root, int n1, int n2) {
// int a=distanceFromNode(root,n1);
// int b=distanceFromNode(root,n2);
//if(a==1 || b==-1) return -1;
Node* lca=LCA(root,n1,n2);
int a=distanceFromNode(lca,n1);
int b=distanceFromNode(lca,n2);
return a+b;
    
}

/* Check HB(1) */
int isBalanced(Node* root) {
if(root==NULL) return 1;
if(root->left==NULL && root->right==NULL) return 1;
int left=height(root->left);
int right=height(root->right);
if(abs(left-right)>1) return 0;
else return isBalanced(root->left) && isBalanced(root->right);
}

int main() {

    Node* root = NULL;
    int choice, value, k, n1, n2, h;
    Node* lcaNode;

    while(1) {

        printf("\n--- BST Menu ---\n");
        printf("1. Insert Node\n");
        printf("2. Delete Node\n");
        printf("3. Display Inorder\n");
        printf("4. Find Height\n");
        printf("5. Find kth Largest Element\n");
        printf("6. Find Depth of Node\n");
        printf("7. Find Lowest Common Ancestor\n");
        printf("8. Find Distance Between Two Nodes\n");
        printf("9. Check if BST is HB(1)\n");
        printf("10. Exit\n");

        printf("Enter choice: ");
        scanf("%d", &choice);

        switch(choice) {

            case 1:
                printf("Enter value: ");
                scanf("%d", &value);
                root=insert(root, value);
                if(root!=NULL)
                printf("Node inserted successfully.\n");
                break;

            case 2:
                printf("Enter value to delete: ");
                scanf("%d", &value);
               root=deleteNode(root,value);
                break;

            case 3:
                printf("Inorder Traversal: ");
                inorder(root);
                printf("\n");
                break;

            case 4:
                h = height(root);
                if(h==-1)
                printf("No tree is present.\n");
                else
                printf("Height of BST: %d\n", h);

                break;

            case 5:
                printf("Enter k: ");
                scanf("%d", &k);

                int count = 0;
                int result=kthLargest(root, k);
                if(result==-1)
                printf("Kth largest element does not exist.\n");
                else

                printf("Kth largest element: %d\n", result);
                

                break;

            case 6:
                printf("Enter node value: ");
                scanf("%d", &value);
                
                int d=findDepth(root,value,0);
                if(d==-1)
                printf("Node not found.\n");
                else
                printf("Depth: %d\n", d);
                break;

            case 7:
                printf("Enter two nodes: ");
                scanf("%d %d", &n1, &n2);
                Node* lcaNode = LCA(root, n1, n2);
                if(lcaNode!=NULL)
                printf("LCA: %d\n", lcaNode->data);
                else
                printf("LCA not found.\n");

                break;

            case 8:
                printf("Enter two nodes: ");
                scanf("%d %d", &n1, &n2);

                int dist = distanceBetweenNodes(root, n1, n2);
                if(dist==-1)
                printf("Nodes not found.\n");
                else
                printf("Distance: %d\n", dist);

                break;

            case 9:
                if(isBalanced(root)==1)
                printf("BST is HB(1).\n");
                else
                printf("BST is NOT HB(1).\n");
                break;

            case 10:
                exit(0);

            default:
                printf("Invalid choice.\n");
        }
    }

    return 0;
}

