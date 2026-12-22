static int getNextContactId()
{
    MYSQL_RES *result;
    MYSQL_ROW row;
    int nextId = 0;

    if (mysql_query(conn,
        "SELECT COALESCE(MAX(contact_id), 0) + 1 FROM contacts"))
    {
        printf("ID error: %s\n", mysql_error(conn));
        return 0;
    }

    result = mysql_store_result(conn);

    if (result == NULL)
        return 0;

    row = mysql_fetch_row(result);

    if (row != NULL)
        nextId = atoi(row[0]);

    mysql_free_result(result);

    return nextId;
}

static void resetContactAutoIncrement()
{
    char query[100];
    int nextId = getNextContactId();

    if (nextId == 0)
        return;

    sprintf(query, "ALTER TABLE contacts AUTO_INCREMENT = %d", nextId);

    if (mysql_query(conn, query))
        printf("Auto increment reset warning: %s\n", mysql_error(conn));
}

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
    char name[101], phone[21], email[101], query[600];
    int id;

    id = getNextContactId();

    if (id == 0)
        return 0;

    mysql_real_escape_string(conn, name, contact->name,
                             strlen(contact->name));

    mysql_real_escape_string(conn, phone, contact->phone,
                             strlen(contact->phone));

    mysql_real_escape_string(conn, email, contact->email,
                             strlen(contact->email));

    sprintf(query,
            "INSERT INTO contacts(contact_id, name, phone, email, call_count) "
            "VALUES(%d, '%s', '%s', '%s', %d)",
            id, name, phone, email, contact->callCount);

    if (!executeQuery(query))
        return 0;

    resetContactAutoIncrement();

    return id;
}

int dbRestoreContact(Contact *contact)
{
    char name[101], phone[21], email[101], query[600];

    if (contact->id <= 0)
        return 0;

    mysql_real_escape_string(conn, name, contact->name,
                             strlen(contact->name));

    mysql_real_escape_string(conn, phone, contact->phone,
                             strlen(contact->phone));

    mysql_real_escape_string(conn, email, contact->email,
                             strlen(contact->email));

    if (!executeQuery("START TRANSACTION"))
        return 0;

    sprintf(query,
            "UPDATE contacts SET contact_id = -contact_id "
            "WHERE contact_id >= %d",
            contact->id);

    if (!executeQuery(query))
    {
        executeQuery("ROLLBACK");
        return 0;
    }

    if (!executeQuery(
        "UPDATE contacts SET contact_id = -contact_id + 1 "
        "WHERE contact_id < 0"))
    {
        executeQuery("ROLLBACK");
        return 0;
    }

    sprintf(query,
            "INSERT INTO contacts(contact_id, name, phone, email, call_count) "
            "VALUES(%d, '%s', '%s', '%s', %d)",
            contact->id, name, phone, email, contact->callCount);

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

    resetContactAutoIncrement();

    return 1;
}

int dbUpdateContact(Contact *contact)
{
    char phone[21], email[101], query[400];

    mysql_real_escape_string(conn, phone, contact->phone,
                             strlen(contact->phone));

    mysql_real_escape_string(conn, email, contact->email,
                             strlen(contact->email));

    sprintf(query,
            "UPDATE contacts SET phone='%s', email='%s' "
            "WHERE contact_id=%d",
            phone, email, contact->id);

    return executeQuery(query);
}

int dbDeleteContact(int id)
{
    char query[200];

    if (!executeQuery("START TRANSACTION"))
        return 0;

    sprintf(query, "DELETE FROM contacts WHERE contact_id=%d", id);

    if (!executeQuery(query))
    {
        executeQuery("ROLLBACK");
        return 0;
    }

    if (mysql_affected_rows(conn) == 0)
    {
        executeQuery("ROLLBACK");
        printf("Contact ID not found in database.\n");
        return 0;
    }

    sprintf(query,
            "UPDATE contacts SET contact_id = -contact_id "
            "WHERE contact_id > %d",
            id);

    if (!executeQuery(query))
    {
        executeQuery("ROLLBACK");
        return 0;
    }

    if (!executeQuery(
        "UPDATE contacts SET contact_id = -contact_id - 1 "
        "WHERE contact_id < 0"))
    {
        executeQuery("ROLLBACK");
        return 0;
    }

    if (!executeQuery("COMMIT"))
    {
        executeQuery("ROLLBACK");
        return 0;
    }

    resetContactAutoIncrement();

    return 1;
}

int dbRecordCall(Contact *contact)
{
    char name[101], query[400];

    mysql_real_escape_string(conn, name, contact->name,
                             strlen(contact->name));

    if (!executeQuery("START TRANSACTION"))
        return 0;

    sprintf(query,
            "UPDATE contacts SET call_count=call_count+1 "
            "WHERE contact_id=%d",
            contact->id);

    if (!executeQuery(query))
    {
        executeQuery("ROLLBACK");
        return 0;
    }

    sprintf(query,
            "INSERT INTO call_log(contact_name) VALUES('%s')",
            name);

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