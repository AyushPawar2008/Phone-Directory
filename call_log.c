void addCallToLog(char name[], char timeValue[])
{
    Call *newNode = (Call *)malloc(sizeof(Call));

    if (newNode == NULL)
    {
        printf("Memory allocation failed.\n");
        return;
    }

    strcpy(newNode->name, name);
    strcpy(newNode->time, timeValue);

    newNode->prev = NULL;
    newNode->next = callHead;

    if (callHead != NULL)
        callHead->prev = newNode;
    else
        callTail = newNode;

    callHead = newNode;
}

void printCallLog(int newestFirst)
{
    Call *current;

    if (callHead == NULL)
    {
        printf("\nCall log is empty.\n");
        return;
    }

    if (newestFirst)
    {
        printf("\n--- NEWEST FIRST ---\n");

        current = callHead;

        while (current != NULL)
        {
            printf("\nName: %s", current->name);
            printf("\nTime: %s\n", current->time);

            current = current->next;
        }
    }
    else
    {
        printf("\n--- OLDEST FIRST ---\n");

        current = callTail;

        while (current != NULL)
        {
            printf("\nName: %s", current->name);
            printf("\nTime: %s\n", current->time);

            current = current->prev;
        }
    }
}

void freeCallLog()
{
    Call *current = callHead;

    while (current != NULL)
    {
        Call *temp = current;
        current = current->next;
        free(temp);
    }

    callHead = NULL;
    callTail = NULL;
}