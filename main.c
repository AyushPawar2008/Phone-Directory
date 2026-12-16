#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <mysql.h>
#include <time.h>

typedef struct Contact
{
    int id;
    char name[50];
    char phone[11];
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

void clearInput();
void readLine(char value[], int size);
int validPhone(char phone[]);

Contact *insertContact(Contact *root, Contact value);
Contact *searchByName(Contact *root, char name[]);
Contact *searchByPhone(Contact *root, char phone[]);
Contact *deleteContact(Contact *root, char name[]);
void displayContacts(Contact *root);
void freeBST(Contact *root);

int pushDeleted(Contact contact);
int isStackEmpty();
Contact popDeleted();
void freeStack();

void addCallToLog(char name[], char timeValue[]);
void printCallLog(int newestFirst);
void freeCallLog();

void collectContacts(Contact *root, Contact arr[], int *count);
void sortByCallCount(Contact arr[], int count);
void displayMostCalled(Contact *root);

int connectDB();
int dbInsertContact(Contact *contact);
int dbUpdateContact(Contact *contact);
int dbDeleteContact(int id);
int dbRecordCall(Contact *contact);
int dbLoadContacts();
int dbLoadCallLog();
void closeDB();

void addNewContact();
void searchContactByName();
void searchContactByPhone();
void updateContactDetails();
void deleteContactDetails();
void undoDelete();
void makeCall();
void showMenu();

#include "db.c"
#include "bst.c"
#include "stack.c"
#include "call_log.c"
#include "sorting.c"

void clearInput()
{
    int ch;

    while ((ch = getchar()) != '\n' && ch != EOF)
    {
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

    for (i = 0; i < 10; i++)
    {
        if (phone[i] < '0' || phone[i] > '9')
            return 0;
    }

    return 1;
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

    printf("Contact added successfully.\n");
}

void searchContactByName()
{
    char name[50];

    printf("\nEnter name to search: ");
    readLine(name, sizeof(name));

    Contact *found = searchByName(root, name);

    if (found == NULL)
    {
        printf("Contact not found.\n");
        return;
    }

    printf("\nContact found.");
    printf("\nID: %d", found->id);
    printf("\nName: %s", found->name);
    printf("\nPhone: %s", found->phone);
    printf("\nEmail: %s", found->email);
    printf("\nCall Count: %d\n", found->callCount);
}

void searchContactByPhone()
{
    char phone[11];

    printf("\nEnter phone number to search: ");
    readLine(phone, sizeof(phone));

    if (!validPhone(phone))
    {
        printf("Enter a valid 10-digit phone number.\n");
        return;
    }

    Contact *found = searchByPhone(root, phone);

    if (found == NULL)
    {
        printf("Contact not found.\n");
        return;
    }

    printf("\nContact found.");
    printf("\nID: %d", found->id);
    printf("\nName: %s", found->name);
    printf("\nPhone: %s", found->phone);
    printf("\nEmail: %s", found->email);
    printf("\nCall Count: %d\n", found->callCount);
}

void updateContactDetails()
{
    char name[50];
    Contact updated;
    Contact *found;

    printf("\nEnter the name of the contact to update: ");
    readLine(name, sizeof(name));

    found = searchByName(root, name);

    if (found == NULL)
    {
        printf("Contact not found.\n");
        return;
    }

    updated = *found;

    printf("Enter new phone number: ");
    readLine(updated.phone, sizeof(updated.phone));

    if (!validPhone(updated.phone))
    {
        printf("Phone number must contain exactly 10 digits.\n");
        return;
    }

    printf("Enter new email: ");
    readLine(updated.email, sizeof(updated.email));

    if (!dbUpdateContact(&updated))
    {
        printf("Contact update failed in the database.\n");
        return;
    }

    strcpy(found->phone, updated.phone);
    strcpy(found->email, updated.email);

    printf("Contact updated successfully.\n");
}

void deleteContactDetails()
{
    char name[50];
    Contact *found;

    printf("\nEnter the name of the contact to delete: ");
    readLine(name, sizeof(name));

    found = searchByName(root, name);

    if (found == NULL)
    {
        printf("Contact not found.\n");
        return;
    }

    Contact deleted = *found;

    if (!pushDeleted(deleted))
    {
        printf("Contact could not be stored for undo.\n");
        return;
    }

    if (!dbDeleteContact(deleted.id))
    {
        popDeleted();
        printf("Contact could not be deleted from the database.\n");
        return;
    }

    root = deleteContact(root, name);

    printf("Contact deleted successfully.\n");
}

void undoDelete()
{
    Contact restored;
    int id;

    if (isStackEmpty())
    {
        printf("\nThere is no deleted contact to restore.\n");
        return;
    }

    restored = popDeleted();

    id = dbInsertContact(&restored);

    if (id == 0)
    {
        pushDeleted(restored);
        printf("Contact could not be restored in the database.\n");
        return;
    }

    restored.id = id;
    restored.left = NULL;
    restored.right = NULL;

    root = insertContact(root, restored);

    if (!bstInsertSuccess)
    {
        dbDeleteContact(restored.id);
        pushDeleted(restored);
        printf("Contact could not be restored because memory allocation failed.\n");
        return;
    }

    printf("Deleted contact restored successfully.\n");
}

void makeCall()
{
    char name[50];
    char timeValue[20];
    time_t currentTime;
    struct tm *localTime;
    Contact *found;

    printf("\nEnter the contact name to call: ");
    readLine(name, sizeof(name));

    found = searchByName(root, name);

    if (found == NULL)
    {
        printf("Contact not found.\n");
        return;
    }

    if (!dbRecordCall(found))
    {
        printf("Call could not be recorded in the database.\n");
        return;
    }

    found->callCount++;

    currentTime = time(NULL);
    localTime = localtime(&currentTime);

    if (localTime == NULL)
    {
        strcpy(timeValue, "Time unavailable");
    }
    else
    {
        strftime(timeValue, sizeof(timeValue),
                 "%Y-%m-%d %H:%M:%S", localTime);
    }

    addCallToLog(found->name, timeValue);

    printf("Call recorded successfully.\n");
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
    printf("========== PHONE DIRECTORY ==========\n");

    if (!connectDB())
    {
        printf("Unable to start Phone Directory.\n");
        return 1;
    }

    if (!dbLoadContacts())
    {
        printf("Unable to load contacts from database.\n");
        closeDB();
        return 1;
    }

    if (!dbLoadCallLog())
    {
        printf("Unable to load call history from database.\n");
        freeBST(root);
        root = NULL;
        closeDB();
        return 1;
    }

    printf("Phone Directory started successfully.\n");

    showMenu();

    freeBST(root);
    freeStack();
    freeCallLog();
    closeDB();

    return 0;
}