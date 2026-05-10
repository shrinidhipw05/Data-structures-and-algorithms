#include <stdio.h>
#include <stdlib.h>

#define M 4 // Order of the B-Tree (m children)
// Max keys = M - 1
// Max children = M
// Min keys (except root) = ceil(M / 2.0) - 1

struct BTreeNode {
    int keys[M - 1];
    struct BTreeNode *child[M];
    int n;
    int leaf;
};

struct BTreeNode *root = NULL;

struct BTreeNode* createNode(int leaf) {
    struct BTreeNode* node = (struct BTreeNode*)malloc(sizeof(struct BTreeNode));
    node->leaf = leaf;
    node->n = 0;
    for (int i = 0; i < M; i++) node->child[i] = NULL;
    return node;
}

void traverse(struct BTreeNode* ptr) {
    if (ptr) {
        int i;
        for (i = 0; i < ptr->n; i++) {
            if (!ptr->leaf) traverse(ptr->child[i]);
            printf("%d ", ptr->keys[i]);
        }
        if (!ptr->leaf) traverse(ptr->child[i]);
    }
}

struct BTreeNode* search(struct BTreeNode* ptr, int k) {
    if (!ptr) return NULL;
    int i = 0;
    while (i < ptr->n && k > ptr->keys[i]) i++;
    if (i < ptr->n && ptr->keys[i] == k) return ptr;
    if (ptr->leaf) return NULL;
    return search(ptr->child[i], k);
}

void splitChild(struct BTreeNode* x, int i, struct BTreeNode* y) {
    struct BTreeNode* z = createNode(y->leaf);
    
    int mid = (M - 1) / 2; // Index of the median key
    z->n = (M - 1) - (mid + 1); // Remaining keys go to the new right node
    
    // Copy the upper half of keys to z
    for (int j = 0; j < z->n; j++) 
        z->keys[j] = y->keys[j + mid + 1];
        
    // Copy the upper half of children to z if it's not a leaf
    if (!y->leaf) {
        for (int j = 0; j < z->n + 1; j++) 
            z->child[j] = y->child[j + mid + 1];
    }
    
    y->n = mid; // Left node keeps the lower half of the keys
    
    // Make room in the parent node (x) for the new child (z)
    for (int j = x->n; j >= i + 1; j--) 
        x->child[j + 1] = x->child[j];
    x->child[i + 1] = z;
    
    // Make room in the parent node (x) for the median key
    for (int j = x->n - 1; j >= i; j--) 
        x->keys[j + 1] = x->keys[j];
        
    x->keys[i] = y->keys[mid]; // Move the median key up
    x->n++;
}

void insertNonFull(struct BTreeNode* x, int k) {
    int i = x->n - 1;
    if (x->leaf) {
        while (i >= 0 && k < x->keys[i]) {
            x->keys[i + 1] = x->keys[i];
            i--;
        }
        x->keys[i + 1] = k;
        x->n++;
    } else {
        while (i >= 0 && k < x->keys[i]) i--;
        i++;
        if (x->child[i]->n == M - 1) { // Node is full
            splitChild(x, i, x->child[i]);
            if (k > x->keys[i]) i++;
        }
        insertNonFull(x->child[i], k);
    }
}

void insert(int k) {
    if (search(root, k)) {
        printf("Error: Duplicate key %d ignored.\n", k);
        return;
    }
    if (!root) {
        root = createNode(1);
        root->keys[0] = k;
        root->n = 1;
    } else {
        if (root->n == M - 1) { // Root is full
            struct BTreeNode* s = createNode(0);
            s->child[0] = root;
            splitChild(s, 0, root);
            int i = (s->keys[0] < k) ? 1 : 0;
            insertNonFull(s->child[i], k);
            root = s;
        } else {
            insertNonFull(root, k);
        }
    }
}

int main() {
    int choice, val;
    while (1) {
        printf("\nB-TREE (Order %d): 1.Insert 2.Traverse 3.Search 4.Exit: ", M);
        if (scanf("%d", &choice) != 1) break;
        switch (choice) {
            case 1: printf("Enter val: "); scanf("%d", &val); insert(val); break;
            case 2: if (!root) printf("Empty data structure!"); else traverse(root); printf("\n"); break;
            case 3: if (!root) printf("Empty!"); else {
                printf("Key: "); scanf("%d", &val);
                printf(search(root, val) ? "Found\n" : "Not Found\n");
            } break;
            case 4: exit(0);
        }
    }
    return 0;
}