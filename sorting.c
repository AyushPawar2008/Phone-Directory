void collectContacts(Contact *root,Contact arr[],int*count)
{
    if(root == NULL)
    return;
//To visit left child
collectContacts(root->left, arr, count);

//Copy Current Contact into array
if(*count < 500)
{
    arr[*count] = *root;
    arr[*count].left = NULL;
    arr[*count].right = NULL;
    (*count)++;
}

//To vist RIght child
collectContacts(root->right, arr, count);
}
void sortByCallCount(Contact arr[], int count)
{
    for(int i = 0; i < count - 1; i++)
    {
        for(int j = 0; j < count - i; j++)
        {
            //Swap if the current contact has fewer calls than next contact
            if (arr[j].callCount < arr[j + 1].callCount)
            {
                Contact temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}    
    // Main function that collects, sorts, and prints the most called contacts 
    void displayMostCalled(Contact *root)
    {
        Contact arr[500];
        int count = 0;

        //Fill the array from the BST
        collectContacts(root, arr, &count);

        //Check if the directory is empty
        if(count == 0)
        {
            printf("\nNo contacts available.\n");
            return;
        }

        //Sort the array by call count 
        sortByCallCount(arr, count);

        //Print the sorted list
        printf("\n--- MOST CALLED CONTACTS ---\n");
        for(int i = 0; i < count; i++)
        {
            printf("\nName: %s",arr[i].name);
             printf("\nPhone: %s",arr[i].phone);
              printf("\nCallCount: %d\n",arr[i].callCount);
        }

    }

