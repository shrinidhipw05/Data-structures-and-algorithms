#include <stdio.h>

// Function to print subset
void printSubset(int subset[], int size) {
    printf("{ ");
    for (int i = 0; i < size; i++)
        printf("%d ", subset[i]);
    printf("}");
}

// Recursive function
int subsetSum(int arr[], int n, int index, int currentSum, int target,
              int subset[], int subsetSize, int selected[]) {

            //  printf("go\n");   
             if(index==n && currentSum!=target) return 0;
    if(currentSum==target) {
        printf("\nSubset 1: ");
        printSubset(subset, subsetSize);

        printf("\nSubset 2: { ");
        for (int i = 0; i < n; i++) {
            if (!selected[i])
                printf("%d ", arr[i]);
        }
        printf("}\n");

        return 1;
    }
     // Include current element
     // Backtrack (exclude)

     subset[subsetSize]=arr[index];
     selected[index]=1;
    currentSum=currentSum+arr[index];
    if(subsetSum(arr,n,index+1,currentSum,target,subset,subsetSize+1,selected)) return 1;
    selected[index]=0;
     currentSum=currentSum-arr[index];
    if(subsetSum(arr,n,index+1,currentSum,target,subset,subsetSize,selected)) return 1;
     
//return 0;

}

int main() {
    int n;

    printf("Enter number of elements: ");
    scanf("%d", &n);

    int arr[n];
    int subset[n];
    int selected[n];

    for (int i = 0; i < n; i++)
        selected[i] = 0;

    printf("Enter elements:\n");
    for (int i = 0; i < n; i++)
        scanf("%d", &arr[i]);

    int totalSum = 0;
    for (int i = 0; i < n; i++)
        totalSum += arr[i];
        
    //Think and write condition about when there cant be two equal partition of subsets possible
    if (totalSum%2!=0) {
        printf("\nCannot be partitioned into two equal subsets.\n");
        return 0;
    }

    int target = totalSum / 2;
    int k=subsetSum(arr,n,0,0,target,
              subset, 0,selected);
    if (k==0) {
        printf("\nCannot be partitioned into two equal subsets.\n");
    }

    return 0;
}
