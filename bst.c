static Contact *insertContactHelper(Contact *root, Contact value)
{
    if (root == NULL)
    {
        Contact *newNode = (Contact *)malloc(sizeof(Contact));

        if (newNode == NULL)
        {
            bstInsertSuccess = 0;
            return NULL;
        }

        *newNode = value;
        newNode->left = NULL;
        newNode->right = NULL;

        return newNode;
    }

    int result = strcmp(value.name, root->name);

    if (result < 0)
    {
        Contact *newLeft = insertContactHelper(root->left, value);

        if (bstInsertSuccess)
            root->left = newLeft;
    }
    else if (result > 0)
    {
        Contact *newRight = insertContactHelper(root->right, value);

        if (bstInsertSuccess)
            root->right = newRight;
    }

    return root;
}

Contact *insertContact(Contact *root, Contact value)
{
    bstInsertSuccess = 1;
    return insertContactHelper(root, value);
}

Contact *searchByName(Contact *root, char name[])
{
    if (root == NULL)
        return NULL;

    int result = strcmp(name, root->name);

    if (result == 0)
        return root;

    if (result < 0)
        return searchByName(root->left, name);

    return searchByName(root->right, name);
}

Contact *searchByPhone(Contact *root, char phone[])
{
    if (root == NULL)
        return NULL;

    if (strcmp(root->phone, phone) == 0)
        return root;

    Contact *found = searchByPhone(root->left, phone);

    if (found != NULL)
        return found;

    return searchByPhone(root->right, phone);
}

Contact *findMinimum(Contact *root)
{
    while (root != NULL && root->left != NULL)
        root = root->left;

    return root;
}

Contact *deleteContact(Contact *root, char name[])
{
    if (root == NULL)
        return NULL;

    int result = strcmp(name, root->name);

    if (result < 0)
        root->left = deleteContact(root->left, name);
    else if (result > 0)
        root->right = deleteContact(root->right, name);
    else
    {
        if (root->left == NULL)
        {
            Contact *temp = root->right;
            free(root);
            return temp;
        }

        if (root->right == NULL)
        {
            Contact *temp = root->left;
            free(root);
            return temp;
        }

        Contact *successor = findMinimum(root->right);

        root->id = successor->id;
        strcpy(root->name, successor->name);
        strcpy(root->phone, successor->phone);
        strcpy(root->email, successor->email);
        root->callCount = successor->callCount;

        root->right = deleteContact(root->right, successor->name);
    }

    return root;
}

void displayContacts(Contact *root)
{
    if (root == NULL)
        return;

    displayContacts(root->left);

    printf("\nID: %d", root->id);
    printf("\nName: %s", root->name);
    printf("\nPhone: %s", root->phone);
    printf("\nEmail: %s", root->email);
    printf("\nCall Count: %d\n", root->callCount);

    displayContacts(root->right);
}

void freeBST(Contact *root)
{
    if (root == NULL)
        return;

    freeBST(root->left);
    freeBST(root->right);
    free(root);
}