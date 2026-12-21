int connectDB()
{
    conn = mysql_init(NULL);

    if (conn == NULL)
    {
        printf("MySQL initialization failed.\n");
        return 0;
    }

    if (mysql_real_connect(conn, "localhost", "phoneuser",
                           "phone123", "contacts_db",
                           3306, NULL, 0) == NULL)
    {
        printf("Connection failed: %s\n", mysql_error(conn));
        mysql_close(conn);
        conn = NULL;
        return 0;
    }

    printf("Connected to MySQL successfully.\n");
    return 1;
}

int executeQuery(char query[])
{
    if (mysql_query(conn, query))
    {
        printf("Database error: %s\n", mysql_error(conn));
        return 0;
    }

    return 1;
}

int dbInsertContact(Contact *contact)
{
    char name[101], phone[21], email[101], query[500];

    mysql_real_escape_string(conn, name, contact->name, strlen(contact->name));
    mysql_real_escape_string(conn, phone, contact->phone, strlen(contact->phone));
    mysql_real_escape_string(conn, email, contact->email, strlen(contact->email));

    sprintf(query,
            "INSERT INTO contacts(name, phone, email, call_count) "
            "VALUES('%s', '%s', '%s', %d)",
            name, phone, email, contact->callCount);

    if (!executeQuery(query))
        return 0;

    return (int)mysql_insert_id(conn);
}

int dbUpdateContact(Contact *contact)
{
    char phone[21], email[101], query[400];

    mysql_real_escape_string(conn, phone, contact->phone, strlen(contact->phone));
    mysql_real_escape_string(conn, email, contact->email, strlen(contact->email));

    sprintf(query,
            "UPDATE contacts SET phone='%s', email='%s' "
            "WHERE contact_id=%d",
            phone, email, contact->id);

    return executeQuery(query);
}

int dbDeleteContact(int id)
{
    char query[150];

    sprintf(query, "DELETE FROM contacts WHERE contact_id=%d", id);
    return executeQuery(query);
}

int dbRecordCall(Contact *contact)
{
    char name[101], query[400];

    mysql_real_escape_string(conn, name, contact->name, strlen(contact->name));

    if (!executeQuery("START TRANSACTION"))
        return 0;

    sprintf(query,
            "UPDATE contacts SET call_count=call_count+1 WHERE contact_id=%d",
            contact->id);

    if (!executeQuery(query))
    {
        executeQuery("ROLLBACK");
        return 0;
    }

    sprintf(query, "INSERT INTO call_log(contact_name) VALUES('%s')", name);

    if (!executeQuery(query))
    {
        executeQuery("ROLLBACK");
        return 0;
    }

    if (!executeQuery("COMMIT"))
    {
        executeQuery("ROLLBACK");
        return 0;
    }

    return 1;
}

int dbLoadContacts()
{
    if (mysql_query(conn,
        "SELECT contact_id, name, phone, email, call_count FROM contacts"))
    {
        printf("Load error: %s\n", mysql_error(conn));
        return 0;
    }

    MYSQL_RES *result = mysql_store_result(conn);

    if (result == NULL)
    {
        printf("Result error: %s\n", mysql_error(conn));
        return 0;
    }

    MYSQL_ROW row;

    while ((row = mysql_fetch_row(result)) != NULL)
    {
        Contact contact;

        contact.id = atoi(row[0]);
        strcpy(contact.name, row[1] ? row[1] : "");
        strcpy(contact.phone, row[2] ? row[2] : "");
        strcpy(contact.email, row[3] ? row[3] : "");
        contact.callCount = atoi(row[4]);

        contact.left = NULL;
        contact.right = NULL;

        root = insertContact(root, contact);

        if (!bstInsertSuccess)
        {
            mysql_free_result(result);
            printf("Memory allocation failed while loading contacts.\n");
            return 0;
        }
    }

    mysql_free_result(result);
    return 1;
}

int dbLoadCallLog()
{
    if (mysql_query(conn,
        "SELECT contact_name, "
        "DATE_FORMAT(call_time, '%Y-%m-%d %H:%i:%s') "
        "FROM call_log ORDER BY call_id ASC"))
    {
        printf("Call log load error: %s\n", mysql_error(conn));
        return 0;
    }

    MYSQL_RES *result = mysql_store_result(conn);

    if (result == NULL)
    {
        printf("Call log result error: %s\n", mysql_error(conn));
        return 0;
    }

    MYSQL_ROW row;

    while ((row = mysql_fetch_row(result)) != NULL)
        addCallToLog(row[0], row[1]);

    mysql_free_result(result);
    return 1;
}

void closeDB()
{
    if (conn != NULL)
    {
        mysql_close(conn);
        conn = NULL;
    }
}