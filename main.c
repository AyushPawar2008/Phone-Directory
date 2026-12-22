#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <mysql.h>
#include <time.h>

typedef struct Contact
{
    int id;
    char name[50];
    char phone[12];
    char email[50];
    int callCount;
    struct Contact *left;
    struct Contact *right;
} Contact;

typedef struct Call
{
    char name[50];
    char time[20];
    struct Call *prev;
    struct Call *next;
} Call;

typedef struct Deleted
{
    Contact contact;
    struct Deleted *next;
} Deleted;

MYSQL *conn = NULL;
Contact *root = NULL;
Call *callHead = NULL;
Call *callTail = NULL;
Deleted *stackTop = NULL;
int bstInsertSuccess = 1;

Contact *insertContact(Contact *root, Contact value);
Contact *searchByName(Contact *root, char name[]);
Contact *searchByPhone(Contact *root, char phone[]);
Contact *deleteContact(Contact *root, char name[]);
void displayContacts(Contact *root);
void freeBST(Contact *root);

int pushDeleted(Contact contact);
Contact popDeleted();
int isStackEmpty();
void freeStack();

void addCallToLog(char name[], char time[]);
void printCallLog(int newestFirst);
void freeCallLog();

void displayMostCalled(Contact *root);

int connectDB();
int executeQuery(char query[]);
int dbInsertContact(Contact *contact);
int dbRestoreContact(Contact *contact);
int dbUpdateContact(Contact *contact);
int dbDeleteContact(int id);
int dbRecordCall(Contact *contact);
int dbLoadContacts();
int dbLoadCallLog();
void closeDB();

#include "db.c"
#include "bst.c"
#include "stack.c"
#include "call_log.c"
#include "sorting.c"

void clearInput()
{
    int c;

    c = getchar();

    while (c != '\n' && c != EOF)
    {
        c = getchar();
    }
}

void readLine(char value[], int size)
{
    if (fgets(value, size, stdin) != NULL)
    {
        value[strcspn(value, "\n")] = '\0';
    }
}

int validPhone(char phone[])
{
    int i;

    if (strlen(phone) != 10)
        return 0;

    for (i = 0; phone[i] != '\0'; i++)
    {
        if (phone[i] < '0' || phone[i] > '9')
            return 0;
    }

    return 1;
}

Contact *searchById(Contact *root, int id)
{
    Contact *found;

    if (root == NULL)
        return NULL;

    if (root->id == id)
        return root;

    found = searchById(root->left, id);

    if (found != NULL)
        return found;

    return searchById(root->right, id);
}

void updateContactIds(Contact *root, int startingId, int change)
{
    if (root == NULL)
        return;

    updateContactIds(root->left, startingId, change);

    if (root->id >= startingId)
        root->id += change;

    updateContactIds(root->right, startingId, change);
}

void addNewContact()
{
    Contact contact = {0};
    int id;

    printf("\nEnter contact name: ");
    readLine(contact.name, sizeof(contact.name));

    if (strlen(contact.name) == 0)
    {
        printf("Name cannot be empty.\n");
        return;
    }

    if (searchByName(root, contact.name) != NULL)
    {
        printf("A contact with this name already exists.\n");
        return;
    }

    printf("Enter phone number: ");
    readLine(contact.phone, sizeof(contact.phone));

    if (!validPhone(contact.phone))
    {
        printf("Phone number must contain exactly 10 digits.\n");
        return;
    }

    printf("Enter email: ");
    readLine(contact.email, sizeof(contact.email));

    contact.callCount = 0;
    contact.left = NULL;
    contact.right = NULL;

    id = dbInsertContact(&contact);

    if (id == 0)
    {
        printf("Contact could not be saved in the database.\n");
        return;
    }

    contact.id = id;

    root = insertContact(root, contact);

    if (!bstInsertSuccess)
    {
        dbDeleteContact(contact.id);
        printf("Contact could not be added because memory allocation failed.\n");
        return;
    }

    printf("Contact added successfully. ID: %d\n", id);
}

void searchContactByName()
{
    char name[50];
    Contact *found;

    printf("\nEnter contact name: ");
    readLine(name, sizeof(name));

    found = searchByName(root, name);

    if (found == NULL)
    {
        printf("Contact not found.\n");
        return;
    }

    printf("\nContact Found\n");
    printf("ID: %d\n", found->id);
    printf("Name: %s\n", found->name);
    printf("Phone: %s\n", found->phone);
    printf("Email: %s\n", found->email);
    printf("Call Count: %d\n", found->callCount);
}

void searchContactByPhone()
{
    char phone[12];
    Contact *found;

    printf("\nEnter phone number: ");
    readLine(phone, sizeof(phone));

    if (!validPhone(phone))
    {
        printf("Invalid phone number.\n");
        return;
    }

    found = searchByPhone(root, phone);

    if (found == NULL)
    {
        printf("Contact not found.\n");
        return;
    }

    printf("\nContact Found\n");
    printf("ID: %d\n", found->id);
    printf("Name: %s\n", found->name);
    printf("Phone: %s\n", found->phone);
    printf("Email: %s\n", found->email);
    printf("Call Count: %d\n", found->callCount);
}

void updateContactDetails()
{
    char name[50];
    Contact *found;
    Contact updated;
    int choice;

    printf("\nEnter contact name to update: ");
    readLine(name, sizeof(name));

    found = searchByName(root, name);

    if (found == NULL)
    {
        printf("Contact not found.\n");
        return;
    }

    updated = *found;

    printf("\n1. Update Phone Number\n");
    printf("2. Update Email\n");
    printf("Enter your choice: ");

    if (scanf("%d", &choice) != 1)
    {
        clearInput();
        printf("Invalid input.\n");
        return;
    }

    clearInput();

    if (choice == 1)
    {
        printf("Enter new phone number: ");
        readLine(updated.phone, sizeof(updated.phone));

        if (!validPhone(updated.phone))
        {
            printf("Phone number must contain exactly 10 digits.\n");
            return;
        }
    }
    else if (choice == 2)
    {
        printf("Enter new email: ");
        readLine(updated.email, sizeof(updated.email));
    }
    else
    {
        printf("Invalid choice.\n");
        return;
    }

    if (!dbUpdateContact(&updated))
    {
        printf("Contact could not be updated in the database.\n");
        return;
    }

    strcpy(found->phone, updated.phone);
    strcpy(found->email, updated.email);

    printf("Contact updated successfully.\n");
}

void deleteContactDetails()
{
    int id;
    Contact *found;
    Contact deleted;
    char name[50];

    printf("\nEnter Contact ID to delete: ");

    if (scanf("%d", &id) != 1)
    {
        clearInput();
        printf("Invalid Contact ID.\n");
        return;
    }

    clearInput();

    found = searchById(root, id);

    if (found == NULL)
    {
        printf("Contact not found.\n");
        return;
    }

    deleted = *found;
    strcpy(name, found->name);

    if (!pushDeleted(deleted))
    {
        printf("Contact could not be deleted because memory allocation failed.\n");
        return;
    }

    if (!dbDeleteContact(id))
    {
        popDeleted();
        printf("Contact could not be deleted from the database.\n");
        return;
    }

    updateContactIds(root, id + 1, -1);

    root = deleteContact(root, name);

    printf("Contact deleted successfully. IDs have been updated.\n");
}

void undoDelete()
{
    Contact deleted;

    if (isStackEmpty())
    {
        printf("\nNo deleted contacts available to restore.\n");
        return;
    }

    deleted = popDeleted();

    if (!dbRestoreContact(&deleted))
    {
        pushDeleted(deleted);
        printf("Contact could not be restored in the database.\n");
        return;
    }

    updateContactIds(root, deleted.id, 1);

    root = insertContact(root, deleted);

    if (!bstInsertSuccess)
    {
        updateContactIds(root, deleted.id + 1, -1);

        if (!dbDeleteContact(deleted.id))
            printf("Warning: Database rollback failed. Check the database before continuing.\n");

        pushDeleted(deleted);

        printf("Contact could not be restored because memory allocation failed.\n");
        return;
    }

    printf("Contact restored successfully. Original ID: %d\n", deleted.id);
}

void makeCall()
{
    char name[50];
    Contact *found;
    time_t currentTime;
    struct tm *timeInfo;
    char callTime[20];

    printf("\nEnter contact name to call: ");
    readLine(name, sizeof(name));

    found = searchByName(root, name);

    if (found == NULL)
    {
        printf("Contact not found.\n");
        return;
    }

    if (!dbRecordCall(found))
    {
        printf("Call could not be recorded.\n");
        return;
    }

    found->callCount++;

    currentTime = time(NULL);
    timeInfo = localtime(&currentTime);

    strftime(callTime, sizeof(callTime), "%Y-%m-%d %H:%M:%S", timeInfo);

    addCallToLog(found->name, callTime);

    printf("\nCall recorded successfully.\n");
    printf("Calling %s at %s\n", found->name, found->phone);
}

void showMenu()
{
    int choice;

    do
    {
        printf("\n========== PHONE DIRECTORY ==========\n");
        printf("1. Add Contact\n");
        printf("2. Search Contact by Name\n");
        printf("3. Search Contact by Phone\n");
        printf("4. Update Contact\n");
        printf("5. Delete Contact\n");
        printf("6. Undo Delete\n");
        printf("7. Display All Contacts\n");
        printf("8. Make a Call\n");
        printf("9. Display Call Log (Newest First)\n");
        printf("10. Display Call Log (Oldest First)\n");
        printf("11. Display Most Called Contacts\n");
        printf("0. Exit\n");
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1)
        {
            clearInput();
            printf("Invalid input. Enter a number.\n");
            continue;
        }

        clearInput();

        switch (choice)
        {
            case 1:
                addNewContact();
                break;

            case 2:
                searchContactByName();
                break;

            case 3:
                searchContactByPhone();
                break;

            case 4:
                updateContactDetails();
                break;

            case 5:
                deleteContactDetails();
                break;

            case 6:
                undoDelete();
                break;

            case 7:
                if (root == NULL)
                    printf("\nNo contacts available.\n");
                else
                    displayContacts(root);
                break;

            case 8:
                makeCall();
                break;

            case 9:
                printCallLog(1);
                break;

            case 10:
                printCallLog(0);
                break;

            case 11:
                displayMostCalled(root);
                break;

            case 0:
                printf("\nExiting Phone Directory.\n");
                break;

            default:
                printf("Invalid choice. Try again.\n");
        }

    } while (choice != 0);
}

int main()
{
    if (!connectDB())
    {
        printf("Database connection failed.\n");
        return 1;
    }

    dbLoadContacts();
    dbLoadCallLog();

    showMenu();

    freeBST(root);
    freeStack();
    freeCallLog();

    closeDB();

    return 0;
}