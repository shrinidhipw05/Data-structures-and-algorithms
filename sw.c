
#include <stdio.h>

#define MAX 10

/* Deque structure */
typedef struct {
    int data[MAX];
    int front;
    int rear;
} Deque;

/* Initialize deque */
void initDeque(Deque *dq) {
    dq->front=-1;
    dq->rear=-1;
}

/* Check if deque is empty */
int isEmpty(Deque *dq) {
    if(dq->front==-1 && dq->rear==-1) return 1;
    return 0;
}

/* Insert index at rear */
void insertRear(Deque *dq, int index) {
    if(isEmpty(dq)==1) {
        dq->front=dq->rear=0;
        dq->data[dq->rear]=index;
   return;
 
}

    dq->rear=(dq->rear+1)%MAX;
    dq->data[dq->rear]=index;

}

/* Delete index from front */
void deleteFront(Deque *dq) {
    if(dq->front==0 && dq->rear==0)
    {dq->front=dq->rear=-1; return;}

    dq->front=(dq->front+1)%MAX;
}

/* Delete index from rear */
void deleteRear(Deque *dq) {
     if(dq->front==0 && dq->rear==0)
    {dq->front=dq->rear=-1; return;}

    dq->rear=(dq->rear-1+MAX)%MAX;

}

int getFront(Deque *dq) { return dq->data[dq->front]; }
int getRear(Deque *dq) { return dq->data[dq->rear];}

/* Sliding Window Maximum */
// void slidingWindowMaximum(int arr[], int n, int k) {
//     int i=0;
//     Deque dq;

//     initDeque(&dq);
//     for(int j=0;j<n;j++)
//     {   
//         i++;

//         if()

//         insertRear(&dq);



//     }
//     printf("%d ", arr[dq.data[dq.front]]);
    
//     printf("%d\n", arr[dq.data[dq.front]]);
// }

void slidingWindowMaximum(int arr[], int n, int k) {
    Deque dq;
    initDeque(&dq);

    for (int i = 0; i < n; i++) {
        // 1. Remove indices that are out of this window (out of bounds)
        if (!isEmpty(&dq) && getFront(&dq) <= i - k) {
            deleteFront(&dq);
        }

        // 2. Remove elements smaller than the current element from the rear
        // Because they will never be the maximum again
        while (!isEmpty(&dq) && arr[getRear(&dq)] <= arr[i]) {
            deleteRear(&dq);
        }

        // 3. Add current element's index to rear
        insertRear(&dq, i);

        // 4. Print the maximum (at front) after the first window is filled
        if (i >= k - 1) {
            printf("%d ", arr[getFront(&dq)]);
        }
    }
    printf("\n");
}

int main() {
    int arr[MAX], n, k, i;

    printf("Enter number of elements: ");
    scanf("%d", &n);
    printf("Enter array elements:\n");
    for(i = 0; i < n; i++) {
        scanf("%d", &arr[i]);
    }
    printf("Enter window size: ");
    scanf("%d", &k);
    if(k<=0 && k>n)
    
    printf("Invalid window size.");
    printf("Maximum of each sliding window:\n");
    slidingWindowMaximum(arr, n, k);
    
    return 0;
}

