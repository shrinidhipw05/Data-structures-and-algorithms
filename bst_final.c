#include <stdio.h>
#include <stdlib.h>
#include <math.h>

typedef struct Node {
    int data;
    struct Node *left, *right;
} Node;

/* Create node */
Node* createNode(int data) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = data;
    newNode->left = newNode->right = NULL;
    return newNode;
}

/* Insert node */
Node* insert(Node* root, int data) {
    if(root == NULL) {
        root = createNode(data);
        return root;
    }
    
    
    if(data < root->data) {
        root->left = insert(root->left, data);
    } else if(data > root->data) {
        root->right = insert(root->right, data);
    } else {
        printf("Error: Node %d already exists.\n", data);
    }
    
    return root;
}

/* Find minimum node */
Node* findMin(Node* root) {
    if(root == NULL) return NULL;
    while(root->left != NULL) {
        root = root->left;
    }
    return root;
}

/* Delete node */
Node* deleteNode(Node* root, int key) {
    if(root == NULL) {
        printf("Node not found.\n");
        return NULL;
    }

    if(key < root->data) {
        root->left = deleteNode(root->left, key);
    } else if(key > root->data) {
        root->right = deleteNode(root->right, key);
    } else {
        // Case 1: No child or 1 child
        if(root->left == NULL) {
            Node* temp = root->right;
            free(root);
            return temp;
        } else if(root->right == NULL) {
            Node* temp = root->left;
            free(root);
            return temp;
        }
        
        // Case 2: Node with two children
        // Get the inorder successor (smallest in the right subtree)
        Node* temp = findMin(root->right);
        
        // Copy the inorder successor's content to this node
        root->data = temp->data;
        
        // Delete the inorder successor
        root->right = deleteNode(root->right, temp->data);
    }
    return root;
}

/* Inorder traversal */
void inorder(Node* root) {
    if(root) {
        inorder(root->left);
        printf("%d ", root->data);
        inorder(root->right);
    }
}

/* Height of BST */
int height(Node* root) {
    if(root == NULL) return -1; // -1 for edges, 0 for nodes
    
    int leftHeight = height(root->left);
    int rightHeight = height(root->right);
    
    return (leftHeight > rightHeight ? leftHeight : rightHeight) + 1;
}

/* kth largest element helper */
void kthLargestUtil(Node* root, int k, int *count, int *result) {
    if(root == NULL || *count >= k) return;
    
    // Reverse inorder traversal: Right, Root, Left
    kthLargestUtil(root->right, k, count, result);
    
    (*count)++;
    if(*count == k) {
        *result = root->data;
        return;
    }
    
    kthLargestUtil(root->left, k, count, result);
}

/* Depth of node (distance from root) */
int findDepth(Node* root, int key) {
    int depth = 0;
    Node* temp = root;
    while(temp != NULL) {
        if(temp->data == key) return depth;
        if(key < temp->data) temp = temp->left;
        else temp = temp->right;
        depth++;
    }
    return -1; // Node not found
}

/* Lowest Common Ancestor */
Node* LCA(Node* root, int n1, int n2) {
    if(root == NULL) return NULL;
    
    // If both n1 and n2 are smaller than root, then LCA lies in left
    if(root->data > n1 && root->data > n2)
        return LCA(root->left, n1, n2);
        
    // If both n1 and n2 are greater than root, then LCA lies in right
    if(root->data < n1 && root->data < n2)
        return LCA(root->right, n1, n2);
        
    return root;
}

/* Distance between two nodes */
int distanceBetweenNodes(Node* root, int n1, int n2) {
    Node* lca = LCA(root, n1, n2);
    if(lca == NULL) return -1;
    
    int d1 = findDepth(lca, n1);
    int d2 = findDepth(lca, n2);
    
    if(d1 == -1 || d2 == -1) return -1; // One or both nodes don't exist
    
    return d1 + d2;
}

/* Helper function for isBalanced */
int isBalancedUtil(Node* root) {
    if (root == NULL) return 0;
    
    int lh = isBalancedUtil(root->left);
    if (lh == -1) return -1; // Left subtree is unbalanced
    
    int rh = isBalancedUtil(root->right);
    if (rh == -1) return -1; // Right subtree is unbalanced
    
    if (abs(lh - rh) > 1) return -1; // Current node is unbalanced
    
    return (lh > rh ? lh : rh) + 1;
}

/* Check HB(1) */
int isBalanced(Node* root) {
    return isBalancedUtil(root) != -1;
}

int main() {
    Node* root = NULL;
    int choice, value, k, n1, n2, h, depth, dist;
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
        if (scanf("%d", &choice) != 1) break;

        switch(choice) {
            case 1:
                printf("Enter value: ");
                scanf("%d", &value);
                root = insert(root, value);
                break;

            case 2:
                printf("Enter value to delete: ");
                scanf("%d", &value);
                root = deleteNode(root, value);
                break;

            case 3:
                printf("Inorder Traversal: ");
                inorder(root);
                printf("\n");
                break;

            case 4:
                if (root == NULL) {
                    printf("No tree is present.\n");
                } else {
                    h = height(root);
                    printf("Height of BST: %d\n", h);
                }
                break;

            case 5:
                printf("Enter k: ");
                scanf("%d", &k);
                int count = 0, result = -1;
                kthLargestUtil(root, k, &count, &result);
                if (count < k) {
                    printf("Kth largest element does not exist.\n");
                } else {
                    printf("Kth largest element: %d\n", result);
                }
                break;

            case 6:
                printf("Enter node value: ");
                scanf("%d", &value);
                depth = findDepth(root, value);
                if(depth == -1) {
                    printf("Node not found.\n");
                } else {
                    printf("Depth: %d\n", depth);
                }
                break;

            case 7:
                printf("Enter two nodes: ");
                scanf("%d %d", &n1, &n2);
                lcaNode = LCA(root, n1, n2);
                if(lcaNode == NULL) {
                    printf("LCA not found (one or both nodes might not exist).\n");
                } else {
                    printf("LCA: %d\n", lcaNode->data);
                }
                break;

            case 8:
                printf("Enter two nodes: ");
                scanf("%d %d", &n1, &n2);
                dist = distanceBetweenNodes(root, n1, n2);
                if(dist == -1) {
                    printf("Distance could not be calculated (nodes might not exist).\n");
                } else {
                    printf("Distance: %d\n", dist);
                }
                break;

            case 9:
                if (isBalanced(root)) {
                    printf("BST is HB(1) (Balanced).\n");
                } else {
                    printf("BST is NOT HB(1) (Unbalanced).\n");
                }
                break;

            case 10:
                exit(0);

            default:
                printf("Invalid choice.\n");
        }
    }
    return 0;
}