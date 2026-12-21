void collectContacts(Contact *root, Contact arr[], int *count)
{
    if (root == NULL)
        return;

    collectContacts(root->left, arr, count);

    if (*count < 500)
    {
        arr[*count] = *root;
        arr[*count].left = NULL;
        arr[*count].right = NULL;
        (*count)++;
    }

    collectContacts(root->right, arr, count);
}

void sortByCallCount(Contact arr[], int count)
{
    for (int i = 0; i < count - 1; i++)
    {
        for (int j = 0; j < count - i - 1; j++)
        {
            if (arr[j].callCount < arr[j + 1].callCount)
            {
                Contact temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

void displayMostCalled(Contact *root)
{
    Contact arr[500];
    int count = 0;

    collectContacts(root, arr, &count);

    if (count == 0)
    {
        printf("\nNo contacts available.\n");
        return;
    }

    sortByCallCount(arr, count);

    printf("\n--- MOST CALLED CONTACTS ---\n");

    for (int i = 0; i < count; i++)
    {
        printf("\nName: %s", arr[i].name);
        printf("\nPhone: %s", arr[i].phone);
        printf("\nCall Count: %d\n", arr[i].callCount);
    }
}
