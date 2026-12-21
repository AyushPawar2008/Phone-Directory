int pushDeleted(Contact contact)
{
    Deleted *newNode = (Deleted *)malloc(sizeof(Deleted));

    if (newNode == NULL)
    {
        printf("Memory allocation failed.\n");
        return 0;
    }

    newNode->contact = contact;
    newNode->contact.left = NULL;
    newNode->contact.right = NULL;
    newNode->next = stackTop;

    stackTop = newNode;

    return 1;
}

int isStackEmpty()
{
    return stackTop == NULL;
}

Contact popDeleted()
{
    Contact emptyContact;
    memset(&emptyContact, 0, sizeof(Contact));

    if (stackTop == NULL)
        return emptyContact;

    Deleted *temp = stackTop;
    Contact restored = temp->contact;

    stackTop = stackTop->next;

    free(temp);

    restored.left = NULL;
    restored.right = NULL;

    return restored;
}

void freeStack()
{
    while (stackTop != NULL)
    {
        Deleted *temp = stackTop;
        stackTop = stackTop->next;
        free(temp);
    }
}