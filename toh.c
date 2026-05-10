// #include <stdio.h>

// void towerOfHanoi(int n, char from_rod, char to_rod, char aux_rod) {
//     if (n == 0) return;
//     towerOfHanoi(n - 1, from_rod, aux_rod, to_rod);
//     printf("Move disk %d from rod %c to rod %c\n", n, from_rod, to_rod);
//     towerOfHanoi(n - 1, aux_rod, to_rod, from_rod);
// }

// int main() {
//     int n = 3; // Number of disks
//     towerOfHanoi(n, 'A', 'C', 'B'); // A, B, and C are rod names
//     return 0;
// }

// #include <stdio.h>

// void generateSubsets(int arr[], int n, int index, int subset[], int subsetSize) {
//     if (index == n) {
//         printf("{ ");
//         for (int i = 0; i < subsetSize; i++) {
//             printf("%d ", subset[i]);
//         }
//         printf("}\n");
//         return;
//     }
//     // Exclude the current element
//     generateSubsets(arr, n, index + 1, subset, subsetSize);
    
//     // Include the current element
//     subset[subsetSize] = arr[index];
//     generateSubsets(arr, n, index + 1, subset, subsetSize + 1);
// }

// int main() {
//     int arr[] = {1, 2, 3};
//     int n = sizeof(arr) / sizeof(arr[0]);
//     int subset[100];
    
//     printf("All subsets:\n");
//     generateSubsets(arr, n, 0, subset, 0);
//     return 0;
// }


// #include <stdio.h>

// int max(int a, int b) { return (a > b) ? a : b; }

// int knapSack(int W, int wt[], int val[], int n) {
//     // Base Case
//     if (n == 0 || W == 0) return 0;
    
//     // If weight is more than capacity, it cannot be included
//     if (wt[n - 1] > W)
//         return knapSack(W, wt, val, n - 1);
//     else
//         return max(val[n - 1] + knapSack(W - wt[n - 1], wt, val, n - 1),
//                    knapSack(W, wt, val, n - 1));
// }

// int main() {
//     int val[] = {1, 7, 11};
//     int wt[] = {1, 2, 3};
//     int W = 5;
//     int n = sizeof(val) / sizeof(val[0]);
    
//     printf("Maximum profit: %d\n", knapSack(W, wt, val, n));
//     return 0;
// }

// #include <stdio.h>

// void printArray(int A[], int n) {
//     for (int i = 0; i < n; i++) {
//         printf("%d", A[i]);
//     }
//     printf("\n");
// }

// void generateBinaryStrings(int n, int A[], int k) {
//     if (n < 1) {
//         printArray(A, k);
//     } else {
//         A[k - n] = 0;
//         generateBinaryStrings(n - 1, A, k);
//         A[k - n] = 1;
//         generateBinaryStrings(n - 1, A, k);
//     }
// }

// int main() {
//     int n = 3; // Length of the string
//     int A[3];
    
//     printf("Binary strings of length %d:\n", n);
//     generateBinaryStrings(n, A, n);
//     return 0;
// }


#include <stdio.h>
#include <stdbool.h>

bool isSubsetSum(int set[], int n, int sum) {
    if (sum == 0) return true;
    if (n == 0) return false;
    
    if (set[n - 1] > sum)
        return isSubsetSum(set, n - 1, sum);
        
    return isSubsetSum(set, n - 1, sum) || 
           isSubsetSum(set, n - 1, sum - set[n - 1]);
}

int main() {
    int set[] = {3, 34, 4, 12, 5, 2};
    int sum = 9;
    int n = sizeof(set) / sizeof(set[0]);
    
    if (isSubsetSum(set, n, sum))
        printf("Found a subset with the given sum (%d)\n", sum);
    else
        printf("No subset with the given sum\n");
    return 0;
}