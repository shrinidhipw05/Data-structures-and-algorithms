
#include <stdio.h>

void swap(int *a,int *b){
    int temp=*a;
    *a=*b;
    *b=temp;
}

void selectionSort(int arr[],int n){

    for(int i=0;i<n-1;i++){
        int min=i;
        for(int j=i+1;j<n;j++){
            if(arr[j]<arr[min])
            min=j;
        }
        if(min!=i)
        swap(&arr[i],&arr[min]);
        }
    }



void bubbleSort(int arr[],int n){
    for(int i=0;i<n-1;i++){
        int flag=0;
        for(int j=0;j<n-1-i;j++){
           if(arr[j]>arr[j+1]){
                swap(&arr[j],&arr[j+1]);
                flag=1;
            }
        }
        if(!flag) break;
    }
}

void insertionSort(int arr[],int n){
    for(int i=1;i<n;i++){
        int j=i-1;
        int key=arr[i];
        while(j>=0 && arr[j]>key){
            arr[j+1]=arr[j];
            j--;
        }
        arr[j+1]=key;
        }
    }


    // 9.2: Merge Sort
// void merge(int arr[], int l, int m, int r) {
//     int n1 = m - l + 1;
//     int n2 = r - m;
//     int L[n1], R[n2];
//     for (int i = 0; i < n1; i++) L[i] = arr[l + i];
//     for (int j = 0; j < n2; j++) R[j] = arr[m + 1 + j];

//     int i = 0, j = 0, k = l;
//     while (i < n1 && j < n2) {
//         if (L[i] <= R[j]) arr[k++] = L[i++];
//         else arr[k++] = R[j++];
//     }
//     while (i < n1) arr[k++] = L[i++];
//     while (j < n2) arr[k++] = R[j++];
// }

// void mergeSort(int arr[], int l, int r) {
//     if (l < r) {
//         int m = l + (r - l) / 2;
//         mergeSort(arr, l, m);
//         mergeSort(arr, m + 1, r);
//         merge(arr, l, m, r);
//     }
// }


void merge(int arr[],int low,int high,int mid){
    int b[high+1];
    int i=low;
    int j=mid+1;
    int k=low;
    while(i<=mid && j<=high){
        if(arr[i]<arr[j]){
        b[k]=arr[i];
        i++;
        }
        else{
            b[k]=arr[j];
            j++;
        }
        k++;

    }
    if(j<=high){
        while(j<=high)
        {b[k]=arr[j];
            j++;k++;
    }
}
else
{
    while(i<=mid){
        b[k]=arr[i];
        i++;
        k++;
    }
}

for(int i=low;i<=high;i++)
{
    arr[i]=b[i];
}
}






void mergeSort(int arr[],int low,int high){
    if(low<high)
    {
        int mid=(low+high)/2;
        mergeSort(arr,low,mid);
        mergeSort(arr,mid+1,high);
        merge(arr,low,high,mid);
    }
}


// 9.3: Quick Sort (Partitioning)
// int partition(int arr[], int low, int high) {
//     int pivot = arr[high];
//     int i = (low - 1);
//     for (int j = low; j < high; j++) {
//         if (arr[j] < pivot) {
//             i++;
//             swap(&arr[i], &arr[j]);
//         }
//     }
//     swap(&arr[i + 1], &arr[high]);
//     return (i + 1);
// }


int partition(int arr[],int low,int high){
    int pivot=arr[low];
    int start=low;
    int end=high;

    while(start<end){
       
      
       while(arr[start]<=pivot)
        start++;
        while(arr[end]>pivot)
        end--;

        if(start<end) swap(&arr[start],&arr[end]);

    }
    swap(&arr[low],&arr[end]);
return end;
}

void quickSort(int arr[], int low, int high) {
    if (low < high) {
        int pi = partition(arr, low, high);
        quickSort(arr, low, pi - 1);
        quickSort(arr, pi + 1, high);
    }
}


void printArray(int arr[], int size) {
    if (size == 0) {
        printf("Empty Array\n");
        return;
    }
    for (int i = 0; i < size; i++) printf("%d ", arr[i]);
    printf("\n");
}

int main() {
    int n;
    printf("Enter number of elements: ");
    if (scanf("%d", &n) != 1 || n < 0) {
        printf("Invalid input size.\n");
        return 1;
    }

    if (n == 0) {
        printf("Array is empty. Nothing to sort.\n");
        return 0;
    }

    int arr[n];
    printf("Enter %d elements: ", n);
    for (int i = 0; i < n; i++) scanf("%d", &arr[i]);

    printf("\nOriginal Array: ");
    printArray(arr, n);

    // To test a specific algorithm, uncomment it below:
   //  bubbleSort(arr, n);
    // selectionSort(arr, n);
     //insertionSort(arr, n);
     mergeSort(arr, 0, n - 1);
    // quickSort(arr, 0, n - 1);
   // heapSort(arr, n);

    printf("Sorted Array:   ");
    printArray(arr, n);

    return 0;
}