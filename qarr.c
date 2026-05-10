#include <stdio.h>
#include <string.h>

#define MAX 10

/* Call structure */
struct Call {
    int callId;
    char callerName[30];
};

/* Circular Queue structure */
struct Queue {
    struct Call q[MAX];
    int front;
    int rear;
};

/* Initialize circular queue */
void initQueue(struct Queue *cq) {
    cq->front=cq->rear=-1;
}

/* Check if queue is empty */
int isEmpty(struct Queue *cq) {
    
if(cq->front==-1) return 1;
return 0;
}

/* Check if queue is full */
int isFull(struct Queue *cq) {
    if(cq->rear!=-1){if((cq->rear)+1%MAX==0) return 1;}
    return 0;
}

/* Add incoming call */
void addCall(struct Queue *cq) {
    struct Call c;
    if(isFull(cq)==1){
    printf("Call queue is full. Cannot add more calls.\n"); return;}

    printf("Enter Call ID: ");
    scanf("%d",&c.callId);
    printf("Enter Caller Name: ");
    scanf("%s",c.callerName);
    if(isEmpty(cq)==1){ 
        cq->front=0;
        
    }
    cq->rear=((cq->rear)+1)%MAX;
     cq->q[cq->rear]=c;
    printf("Call added successfully.\n");
}

/* Serve call */
void serveCall(struct Queue *cq) {
  if(isEmpty(cq)){  printf("No calls to serve.\n"); return;}
    printf("Serving Call ID: %d, Caller: %s\n",
           cq->q[cq->front].callId,
           cq->q[cq->front].callerName);
    if(cq->front==cq->rear){ cq->front=cq->rear=-1;}
    else
    cq->front=((cq->front)+1)%MAX;
    
}

/* Display waiting calls and count */
void displayAndCount(struct Queue *cq) {
    int i=cq->front, count = 0;
    if(isEmpty(cq)){
    printf("No calls waiting.\n");
    return;
    }
    printf("Waiting Calls:\n");
    while(1){
    printf("Call ID: %d, Caller: %s\n",
               cq->q[i].callId,
               cq->q[i].callerName);
               count++;
        if(i==cq->rear) break;
        i=(i+1)%MAX;
    }


    printf("Total Waiting Calls: %d\n", count);
}

/* Main function */
int main() {
    struct Queue cq;
    int choice;

     initQueue(&cq);

    while (1) {
        printf("\n--- Call Centre Management (Circular Queue) ---\n");
        printf("1. Add Incoming Call\n");
        printf("2. Serve Call\n");
        printf("3. Display Waiting Calls & Count\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addCall(&cq);
                break;

            case 2:
                serveCall(&cq);
                break;

            case 3:
                displayAndCount(&cq);
                break;

            case 4:
                printf("Exiting program.\n");
                return 0;

            default:
                printf("Invalid choice.\n");
        }
    }
}