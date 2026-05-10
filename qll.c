#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Patient node structure */
struct Patient {
    int id;
    char name[30];
    char department[30];
    struct Patient *next;
};

/* Queue structure */
struct Queue {
    struct Patient *front;
    struct Patient *rear;
};

/* Initialize queue */
void initQueue(struct Queue *q) {
    q->front=NULL;
    q->rear=NULL;
}

/* Check if queue is empty */
int isEmpty(struct Queue *q) {
    if(q->front==NULL) return 1;
    else return 0;
}

/* 1. Add patient (Enqueue) */
void addPatient(struct Queue *q) {
    struct Patient *newNode =
        (struct Patient *)malloc(sizeof(struct Patient));
    if(newNode == NULL) {
        printf("Memory allocation failed.\n");
        return;
    }
   // printf("Memory allocation failed.\n");
    printf("Enter Patient ID: ");
    scanf("%d",&newNode->id);
    printf("Enter Patient Name: ");
    scanf(" %[^\n]", newNode->name);
    printf("Enter Consulting Department: ");
    scanf(" %[^\n]", newNode->department);
    printf("Patient added to queue.\n");
    if(isEmpty(q))
    {   newNode->next=NULL;
        q->front=q->rear=newNode;
        return;
    }
    else
    {   newNode->next=NULL;
        q->rear->next=newNode;
        q->rear=newNode;
        return;
    }
}

/* 2. Serve patient (Dequeue) */
void servePatient(struct Queue *q) {
    if(isEmpty(q)) {
    printf("No patients to serve.\n"); return;
    }
    printf("Serving Patient:\n");
    struct Patient *temp = q->front;
    printf("ID: %d, Name: %s, Department: %s\n",
           temp->id, temp->name, temp->department);
q->front=q->front->next;
free(temp);
	
}

/* 3. Display current patient */
void displayCurrentPatient(struct Queue *q) {
 if(isEmpty(q)){  printf("No patient is currently being consulted.\n"); return;}
   printf("Current Patient:\n");
   printf("ID: %d, Name: %s, Department: %s\n",
           q->front->id,
           q->front->name,
           q->front->department);
}

/* 4. Display waiting patients and count */
void displayWaitingAndCount(struct Queue *q) {
   if(isEmpty(q)) {
       printf("No patients waiting.\n");
       return;
   }
   struct Patient *temp=q->front;
   int count=0;
    printf("Waiting Patients:\n");
    while(temp!=NULL){
    printf("ID: %d, Name: %s, Department: %s\n",
               temp->id, temp->name, temp->department);
               count++;
               temp=temp->next;}
    printf("Total Waiting Patients: %d\n", count);
}

/* 5. Display patients consulting a particular department */
void displayByDepartment(struct Queue *q) {
    if(isEmpty(q)) {
        printf("No patients in the queue.\n");
        return;
    }
    char dept[30];
    int found = 0;
    printf("Enter Department Name: ");
    scanf(" %[^\n]", dept);

    printf("Patients consulting %s:\n", dept);
    int c=0;
    struct Patient *temp = q->front;
    while(temp!=NULL)
    {
        if(strcmp(temp->department,dept)==0)
        {
    printf("ID: %d, Name: %s\n",
                   temp->id, temp->name); c++;
    }
    temp=temp->next;
}       
if(c==0)
    printf("No patients found for this department.\n");
}

/* Main function */
int main() {
    struct Queue q;
    int choice;

    initQueue(&q);

    while (1) {
        printf("\n--- Hospital Patient Queue Menu ---\n");
        printf("1. Add Patient\n");
        printf("2. Serve Patient\n");
        printf("3. Display Current Patient\n");
        printf("4. Display Waiting Patients & Count\n");
        printf("5. Display Patients by Department\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addPatient(&q);
                break;

            case 2:
                servePatient(&q);
                break;

            case 3:
                displayCurrentPatient(&q);
                break;

            case 4:
                displayWaitingAndCount(&q);
                break;

            case 5:
                displayByDepartment(&q);
                break;

            case 6:
                printf("Exiting program.\n");
                return 0;

            default:
                printf("Invalid choice.\n");
        }
    }
}