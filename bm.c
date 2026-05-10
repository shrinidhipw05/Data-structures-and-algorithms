
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Page {
    char url[100];
    struct Page *prev;  // newer page (left)
    struct Page *next;  // older page (right)
};

/* 1. Visit a new page (insert at head / left side) */
void visitPage(struct Page **head, struct Page **current) {
    struct Page *newNode = (struct Page *)malloc(sizeof(struct Page));

    printf("Enter URL: ");
    scanf(" %[^\n]", newNode->url);
    printf("Visited new page: %s\n", newNode->url);
    newNode->prev=NULL;
    newNode->next=*head;
    if(*head==NULL)
    {
        *current=newNode;
        *head=newNode;
        return;
    }
    else{
        (*head)->prev=newNode;
        *head=newNode;
        *current=newNode;
        return;
    }
}

/* 2. Go back (move to older page → right) */
void goBack(struct Page **current) {
   if(*current==NULL || (*current)->next==NULL){ printf("No back page available.\n"); return; }
   else
   {
    *current=(*current)->next;
    printf("Moved back to: %s\n", (*current)->url);
    return;
}
}

/* 3. Go forward (move to newer page → left) */
void goForward(struct Page **current) {
    if(*current==NULL || (*current)->prev==NULL){printf("No forward page available.\n"); return; }
    else{
        *current=(*current)->prev;
    printf("Moved forward to: %s\n", (*current)->url);
}
}

/* 4. Display current page */
void displayCurrent(struct Page *current) {
   if(current==NULL){ printf("No page is currently open.\n"); return; }
   else{

    printf("Current page: %s\n", current->url);
    return;
   }
}

/* 5. Display history backward (older pages → right) */
void displayBackward(struct Page *current) {
    

    if(current==NULL)
    {
    printf("History is empty.\n");
    return;}
    struct Page *temp = current;
   

    printf("Browser history (backward):\n");
     while(current!=NULL){

    printf("%s\n", current->url);
    current=current->next;
     }
    
}

/* 6. Display history forward (newer pages → left) */
void displayForward(struct Page *current) {
    if(current==NULL)
    {
    printf("History is empty.\n");
    return;}

    printf("Browser history (forward):\n");
    while(current!=NULL)
    {
    printf("%s\n", current->url);
    current=current->prev;
    }
}

/* 7. Delete all occurrences of a page */
void deletePage(struct Page **head, struct Page **current) {
    char target[100];
    struct Page *temp = *head;
    int found = 0;
    int currentDeleted = 0;
    
    printf("Enter URL to delete: ");
    scanf(" %[^\n]",target);
    if(*head==NULL) {    printf("Page not found in history.\n");
return;
}

    if(strcmp((*head)->url,target)==0)
    {
        *head=(*head)->next;
        (*head)->prev==NULL;
        if(strcmp((*current)->url,target)==0)
        {
             *current=*head; currentDeleted++;
        }
    }

    while(temp!=NULL)
    {
        if(strcmp(temp->url,target)==0)
        {
            found++;
            if(temp==*current)
            {
                *current=*head; currentDeleted++;
            }
           if (temp->prev!=NULL) temp->prev->next=temp->next;
            if(temp->next!=NULL) temp->next->prev=temp->prev;
        }
        temp=temp->next;
    }

    if(found==0){
    printf("Page not found in history.\n");
    }
    else if(found!=0 && currentDeleted!=0){
    printf("Page(s) deleted. Current page reset to head.\n");
    }
    else if(found!=0 && currentDeleted==0){
    printf("Page(s) deleted. Current page unchanged.\n");
    }
    else
    return;
}

/* 8. Main */
int main() {
    struct Page *head = NULL;
    struct Page *current = NULL;
    int choice;

    while (1) {
        printf("\n--- Browser Navigation Menu ---\n");
        printf("1. Visit New Page\n");
        printf("2. Go Back\n");
        printf("3. Go Forward\n");
        printf("4. Display Current Page\n");
        printf("5. Display History Backward\n");
        printf("6. Display History Forward\n");
        printf("7. Delete Specific Page\n");
        printf("8. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: visitPage(&head, &current); break;
            case 2: goBack(&current); break;
            case 3:  goForward(&current); break;
            case 4: displayCurrent(current); break;
            case 5:  displayBackward(current); break;
            case 6:  displayForward(current); break;
            case 7: deletePage(&head, &current); break;
            case 8: printf("Exiting program.\n"); exit(0);
            default: printf("Invalid choice!\n");
        }
    }
}

