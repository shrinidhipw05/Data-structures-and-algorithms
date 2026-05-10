

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Contact {
    char name[50];
    int extensionNumber;
    struct Contact* left;
    struct Contact* right;
} Contact;

/* Create new contact node */
Contact* createContact(char name[], int ext) {
    Contact* contact=(Contact*)malloc(sizeof(Contact));
    
    strcpy(contact->name,name); //
    contact->extensionNumber=ext;
    contact->left=NULL;
    contact->right=NULL;
    return contact;
}


int check(Contact* root, int ext)
{
    if(root==NULL) return 1;
     if(ext<root->extensionNumber)
    return check(root->left,ext);
    else if(ext>root->extensionNumber)
    return check(root->right,ext);
    if(root->extensionNumber==ext) return 0;
    else return 1;
    
}

/* Insert into BST */
Contact* insert(Contact* root, char name[], int ext) {
  
  // {printf("Extension number already exists!\n"); break;}
    Contact *contact=createContact(name,ext);
    if(root==NULL)
    {  // root=(Contact*)malloc(sizeof(Contact));
    
    //    if(root!=NULL){ root->extensionNumber=ext;
    //     strcpy(root->name,name);
    //     root->left=root->right=NULL;
    //    }
    return contact;
    }
       
    if(check(root,ext)==1)
    {
       
    if(ext<root->extensionNumber)
    root->left=insert(root->left,name,ext);
    else if(ext>root->extensionNumber)
    root->right=insert(root->right,name,ext);
    
    
    return root;
}
else
    {
        printf("Extension number already exists!\n");
        return root;
    }
   
    
    //*

}

/* Search by extension */
Contact* searchByExtension(Contact* root, int ext) {
    if(root==NULL) return root;
    if(ext<root->extensionNumber)
    root=searchByExtension(root->left,ext);
    else if(ext>root->extensionNumber)
    root=searchByExtension(root->right,ext);
    return root;
}

/* Search by name (full traversal) */
Contact* searchByName(Contact* root, char name[]) {
Contact *temp;
if(root==NULL) return root;
else
{
    if(strcmp(name,root->name)==0)
    return root;
    else
    {
        temp=searchByName(root->left,name);
        if(temp!=NULL)
        return temp;
        else
        return searchByName(root->right,name);
    }
}
   return root; 
}

/* Find minimum node */
Contact* findMin(Contact* root) {
    if(root==NULL) return root;
    while(root->left!=NULL)
    {root=root->left;}
    return root;
    

}

/* Delete contact */
Contact* deleteContact(Contact* root, int ext) {
    if(root==NULL) return root;
    // if(root->extensionNumber==ext){
    //     Contact *temp1=findMin(root->right);
    //     root->extensionNumber=temp1->extensionNumber;
    //     strcpy(root->name,temp1->name);
    //     temp1==NULL;
    //     return root;
    // }
    if(ext<root->extensionNumber)
    root->left=deleteContact(root->left,ext);
    else if(ext>root->extensionNumber)
    root->right=deleteContact(root->right,ext);
    else
    {
        if(root->left==NULL && root->right==NULL)
        {
            free(root);
            return NULL;
        }
        if(root->left==NULL)
       { Contact* temp=root->right;
        free(root);
        return temp;
    }
    if(root->right==NULL)
    {
        Contact* temp=root->left;
        free(root);
        return temp;
    }
    else{Contact *temp=findMin(root->right);
    root->extensionNumber=temp->extensionNumber;
    root->right=deleteContact(root->right,temp->extensionNumber);
    }
    }
    //if(root!=NULL)
   
    return root;
    
    }
    
    
    
   // printf("Contact deleted successfully.\n");



/* Count contacts */
int countContacts(Contact* root) {
    if(root==NULL) return 0;
    if(root->right==NULL && root->left==NULL) return 1;
    else
    return countContacts(root->left)+1+countContacts(root->right);
}

/* Display contacts (sorted) */
void displayContacts(Contact* root) {
    if(root==NULL)
    {printf("No contacts available.\n"); return;}
    
   if(root->left!=NULL)
   {displayContacts(root->left);}
    printf("Name: %s | Extension: %d\n",
           root->name, root->extensionNumber);
   if(root->right!=NULL)displayContacts(root->right);


}

int main() {

    Contact* root = NULL;
    int choice, ext;
    char name[50];
    Contact* result;

    while(1) {

        printf("\n--- Contact List Organizer ---\n");
        printf("1. Insert Contact\n");
        printf("2. Search by Extension\n");
        printf("3. Search by Name\n");
        printf("4. Delete Contact\n");
        printf("5. Count Contacts\n");
        printf("6. Display Contacts (Sorted by Extension)\n");
        printf("7. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch(choice) {

            case 1:
                printf("Enter Name: ");
                scanf("%s", name);
                printf("Enter 4-digit Extension: ");
                scanf("%d", &ext);
                
                root=insert(root,name,ext);
                if(root!=NULL)
                printf("Contact inserted successfully.\n");
                break;

            case 2:
                printf("Enter Extension to search: ");
                scanf("%d", &ext);
                result=searchByExtension(root,ext);
                 if(result==NULL)
                printf("Contact not found.\n");
                else
                printf("Found: %s\n", result->name);
               
                break;

            case 3:
                printf("Enter Name to search: ");
                scanf("%s", name);
                result=searchByName(root,name);
                if(result==NULL)
                printf("Contact not found.\n");
                else
                
               
                printf("Found: Extension %d\n", result->extensionNumber);
                
                break;

            case 4:
                printf("Enter Extension to delete: ");
                scanf("%d", &ext);
                if(searchByExtension(root,ext)==NULL)
                printf("Contact not found.\n");
                else
                {root=deleteContact(root,ext);
                printf("Contact deleted successfully.\n");}
                break;

            case 5:
                printf("Total Contacts: %d\n", countContacts(root));
                break;

            case 6:
                //if(root==NULL)
                
                displayContacts(root);
                
                break;

            case 7:
                exit(0);

            default:
                printf("Invalid choice.\n");
        }
    }

    return 0;
}

