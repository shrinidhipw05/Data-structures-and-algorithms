#include <stdio.h>
#include <stdlib.h>

struct Node {
    int digit;
    struct Node *next;
};

/* Insert digit at end */
void insert(struct Node **head, int digit) {
    struct Node* newNode=(struct Node*)malloc(sizeof(struct Node));
    newNode->digit=digit;
    if(*head==NULL)
    {
        newNode->next=NULL;
        *head=newNode;
        return;
    }
    newNode->next=*head;
    *head=newNode;

}

/* Create list from digit array (reverse order) */
struct Node* createList(int digits[], int n) {
    struct Node *head=NULL;
    for(int i=0;i<n;i++)
    {
        insert(&head,digits[i]);
    }
    return head;
}

/* Add two big integers */
struct Node* addLists(struct Node *l1, struct Node *l2) {
    struct Node *result = NULL;
    int carry = 0, sum;

    while(l1!=NULL || l2!=NULL || carry==1)
    {

        int a=(l1==NULL)?0:l1->digit;
        int b=(l2==NULL)?0:l2->digit;
        int sum=a+b+carry;
        carry=sum/10;
        insert(&result,sum%10);
       if(l1!=NULL) l1=l1->next;
        if(l2!=NULL)l2=l2->next;


    }
    
    return result;
}

/* Display number in correct order */
void display(struct Node *head) {
    while(head!=NULL){
    printf("%d", head->digit);
    head=head->next;
    }
}

/* Main */
int main() {
    int n1, n2, i;
    int num1[100], num2[100];
    struct Node *list1, *list2, *result;

    printf("Enter number of digits of first number: ");
    scanf("%d",&n1);
    printf("Enter digits of first number:\n");
    for(int i=0;i<n1;i++)
    {
    scanf("%d", &num1[i]);
    }
    printf("Enter number of digits of second number: ");
     scanf("%d",&n2);
    printf("Enter digits of second number:\n");
    for(int i=0;i<n2;i++)
    {
    scanf("%d", &num2[i]);
    }
    list1 =createList(num1,n1); 
    list2 = createList(num2,n2);

    result = addLists(list1,list2);

    printf("\nSum = ");
    display(result);
    printf("\n");

    return 0;
}