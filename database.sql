CREATE DATABASE IF NOT EXISTS contacts_db;

USE contacts_db;

CREATE TABLE IF NOT EXISTS contacts
(
    contact_id INT AUTO_INCREMENT PRIMARY KEY,
    name VARCHAR(50) NOT NULL UNIQUE,
    phone VARCHAR(10) NOT NULL,
    email VARCHAR(50),
    call_count INT NOT NULL DEFAULT 0
);

CREATE TABLE IF NOT EXISTS call_log
(
    call_id INT AUTO_INCREMENT PRIMARY KEY,
    contact_name VARCHAR(50) NOT NULL,
    call_time DATETIME NOT NULL DEFAULT CURRENT_TIMESTAMP
);

CREATE USER IF NOT EXISTS 'phoneuser'@'localhost'
IDENTIFIED BY 'phone123';

GRANT ALL PRIVILEGES ON contacts_db.*
TO 'phoneuser'@'localhost';