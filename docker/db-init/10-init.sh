#!/bin/bash
# Runs once, when the MySQL data volume is first created.
# Creates the four databases, a user for them, then imports the dumps from /dumps.
set -e
MYSQL="mysql -uroot -p${MYSQL_ROOT_PASSWORD}"

for db in auth characters world playerbots; do
    if [ ! -f "/dumps/${db}.sql" ]; then
        echo "Missing /dumps/${db}.sql - put the four .sql files from the database zip in ./dumps" >&2
        exit 1
    fi
done

$MYSQL <<SQL
CREATE DATABASE auth       CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci;
CREATE DATABASE characters CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci;
CREATE DATABASE world      CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci;
CREATE DATABASE playerbots CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci;
GRANT ALL PRIVILEGES ON auth.*       TO '${MYSQL_USER}'@'%';
GRANT ALL PRIVILEGES ON characters.* TO '${MYSQL_USER}'@'%';
GRANT ALL PRIVILEGES ON world.*      TO '${MYSQL_USER}'@'%';
GRANT ALL PRIVILEGES ON playerbots.* TO '${MYSQL_USER}'@'%';
FLUSH PRIVILEGES;
SQL

for db in auth characters playerbots world; do
    echo "Importing ${db}.sql ..."
    $MYSQL "$db" < "/dumps/${db}.sql"
done
echo "Database import finished."
