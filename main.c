
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <mysql.h>
#include <time.h>

#define MAX_CONTACTS 500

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

Contact *insertContact(Contact *root, Contact value);
void addCallToLog(char name[], char timeValue[]);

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

void readLine(char text[], int size)
{
    if (fgets(text, size, stdin) != NULL)
    {
        text[strcspn(text, "\n")] = '\0';
    }
    else
    {
        text[0] = '\0';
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
    Contact contact;

    printf("\nEnter contact name: ");
    readLine(contact.name, sizeof(contact.name));

    if (strlen(contact.name) == 0)
    {
        printf("Name cannot be empty.\n");
        return;
    }

    if (searchByName(root, contact.name) != NULL)
    {
        printf("Contact already exists.\n");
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

    int id = dbInsertContact(&contact);

    if (id == 0)
    {
        printf("Contact could not be saved in the database.\n");
        return;
    }

    contact.id = id;
    root = insertContact(root, contact);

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

    printf("\nContact found:");
    printf("\nID: %d", found->id);
    printf("\nName: %s", found->name);
    printf("\nPhone: %s", found->phone);
    printf("\nEmail: %s", found->email);
    printf("\nCall Count: %d\n", found->callCount);
}

void searchContactByPhone()
{
    char phone[20];

    printf("\nEnter phone number: ");
    readLine(phone, sizeof(phone));

    Contact *found = searchByPhone(root, phone);

    if (found == NULL)
    {
        printf("Contact not found.\n");
        return;
    }

    printf("\nContact found:");
    printf("\nName: %s", found->name);
    printf("\nPhone: %s", found->phone);
    printf("\nEmail: %s\n", found->email);
}

void updateContactDetails()
{
    char name[50];
    int choice;

    printf("\nEnter contact name to update: ");
    readLine(name, sizeof(name));

    Contact *found = searchByName(root, name);

    if (found == NULL)
    {
        printf("Contact not found.\n");
        return;
    }

    Contact updated = *found;

    printf("\n1. Update phone number");
    printf("\n2. Update email");
    printf("\nEnter choice: ");

    if (scanf("%d", &choice) != 1)
    {
        clearInput();
        printf("Invalid choice.\n");
        return;
    }

    clearInput();

    if (choice == 1)
    {
        printf("Enter new phone number: ");
        readLine(updated.phone, sizeof(updated.phone));

        if (!validPhone(updated.phone))
        {
            printf("Invalid phone number. Enter exactly 10 digits.\n");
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
        printf("Update failed in database.\n");
        return;
    }

    updateContact(found, updated.phone, updated.email);

    printf("Contact updated successfully.\n");
}

void deleteContactDetails()
{
    char name[50];

    printf("\nEnter contact name to delete: ");
    readLine(name, sizeof(name));

    Contact *found = searchByName(root, name);

    if (found == NULL)
    {
        printf("Contact not found.\n");
        return;
    }

    Contact deleted = *found;

    if (!pushDeleted(deleted))
    {
        printf("Contact deletion cancelled because Undo storage failed.\n");
        return;
    }

    if (!dbDeleteContact(deleted.id))
    {
        Contact temp = popDeleted();
        printf("Database deletion failed. Contact was not deleted.\n");
        return;
    }

    root = deleteContact(root, name);

    printf("Contact deleted successfully.\n");
}

void undoDelete()
{
    if (isStackEmpty())
    {
        printf("\nNothing to undo.\n");
        return;
    }

    Contact restored = stackTop->contact;

    if (searchByName(root, restored.name) != NULL)
    {
        printf("A contact with this name already exists.\n");
        return;
    }

    int id = dbInsertContact(&restored);

    if (id == 0)
    {
        printf("Could not restore contact in database.\n");
        return;
    }

    restored.id = id;

    Contact popped = popDeleted();
    root = insertContact(root, restored);

    printf("Contact restored successfully: %s\n", popped.name);
}

void makeCall()
{
    char name[50];
    char timeValue[20];

    printf("\nEnter contact name to call: ");
    readLine(name, sizeof(name));

    Contact *found = searchByName(root, name);

    if (found == NULL)
    {
        printf("Contact not found.\n");
        return;
    }

    if (!dbRecordCall(found))
    {
        printf("Could not save call in database.\n");
        return;
    }

    found->callCount++;

    time_t currentTime = time(NULL);
    struct tm *localTime = localtime(&currentTime);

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
        printf("\n========== PHONE DIRECTORY ==========");
        printf("\n1. Add Contact");
        printf("\n2. View All Contacts (A-Z)");
        printf("\n3. Search Contact by Name");
        printf("\n4. Search Contact by Phone");
        printf("\n5. Update Contact");
        printf("\n6. Delete Contact");
        printf("\n7. Undo Delete");
        printf("\n8. Make a Call");
        printf("\n9. View Call Log (Newest First)");
        printf("\n10. View Call Log (Oldest First)");
        printf("\n11. Most Called Contacts");
        printf("\n0. Exit");
        printf("\nEnter your choice: ");

        if (scanf("%d", &choice) != 1)
        {
            clearInput();
            printf("Please enter a valid number.\n");
            continue;
        }

        clearInput();

        switch (choice)
        {
            case 1:
                addNewContact();
                break;

            case 2:
                displayContacts(root);
                break;

            case 3:
                searchContactByName();
                break;

            case 4:
                searchContactByPhone();
                break;

            case 5:
                updateContactDetails();
                break;

            case 6:
                deleteContactDetails();
                break;

            case 7:
                undoDelete();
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
                printf("Exiting Phone Directory...\n");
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
        printf("Unable to start Phone Directory.\n");
        return 1;
    }

    if (!dbLoadContacts())
    {
        printf("Warning: Contacts could not be loaded.\n");
    }

    if (!dbLoadCallLog())
    {
        printf("Warning: Call history could not be loaded.\n");
    }

    showMenu();

    freeBST(root);
    freeStack();
    freeCallLog();
    closeDB();

    return 0;
}
