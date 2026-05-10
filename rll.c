#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Stack node structure */
struct Node {
    char data;
    struct Node *next;
};

/* Push character onto stack */
void push(struct Node **top, char ch) {
    struct Node *newNode = (struct Node *)malloc(sizeof(struct Node));

    newNode->data=ch;
    newNode->next=*top;
    *top=newNode;

if(!newNode)
   printf("Memory allocation failed.\n");
   
   }

/* Pop character from stack */
char pop(struct Node **top) {
    struct Node *temp = *top;
    char ch = temp->data;
	(*top)=(*top)->next;
    free(temp);
    return ch;
}

/* Reverse string using linked list stack */
//Since str[] is an array, it will be passed using pass by reference!
void reverseString(char str[]) {
    struct Node *top = NULL;
    int i;
    for(int i=0;i<strlen(str);i++)
    {
        push(&top,str[i]);
    }
	for(int i=0;i<strlen(str);i++)
    {
        str[i]=pop(&top);
    }
}

/* Main function */
int main() {
    char str[100];

    printf("Enter a string: ");
    scanf("%s", str);
    reverseString(str);
    printf("Reversed string: %s\n", str);

    return 0;
}
