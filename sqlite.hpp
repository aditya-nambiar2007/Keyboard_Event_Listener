#include <iostream>
#include <string>
#include <vector>
#include <sqlite3.h>

struct Shortcut
{
    std::string shortcut;
    std::string exe_path_or_command;
    std::string programName;
};

void
init()
{
    sqlite3 *DB;
    std::string sql = "CREATE TABLE IF NOT EXISTS SHORTCUTS("
                      "KEY TEXT UNIQUE  NOT NULL, "
                      "PROGRAM TEXT UNIQUE  NOT NULL, "
                      "PROGRAM_NAME  VARCHAR(40)  NOT NULL) ";
    int exit = 0;
    exit = sqlite3_open("shortcuts.db", &DB);
    char *messaggeError;
    exit = sqlite3_exec(DB, sql.c_str(), NULL, 0, &messaggeError);

    if (exit != SQLITE_OK)
    {
        std::cerr << "Error Create Table" << std::endl;
        sqlite3_free(messaggeError);
    }
    sqlite3_close(DB);
}

void insert(Shortcut s)
{
    sqlite3 *DB;
    if (sqlite3_open("shortcuts.db", &DB) != SQLITE_OK)
    {
        std::cerr << "Error opening database: " << sqlite3_errmsg(DB) << std::endl;
        sqlite3_close(DB);
        return;
    }

    sqlite3_stmt *stmt;
    const char *sql = "INSERT INTO SHORTCUTS (KEY, PROGRAM, PROGRAM_NAME) VALUES (?, ?, ?)";

    if (sqlite3_prepare_v2(DB, sql, -1, &stmt, nullptr) != SQLITE_OK ||
        sqlite3_bind_text(stmt, 1, s.shortcut.c_str(), -1, SQLITE_TRANSIENT) != SQLITE_OK ||
        sqlite3_bind_text(stmt, 2, s.exe_path_or_command.c_str(), -1, SQLITE_TRANSIENT) != SQLITE_OK ||
        sqlite3_bind_text(stmt, 3, s.programName.c_str(), -1, SQLITE_TRANSIENT) != SQLITE_OK ||
        sqlite3_step(stmt) != SQLITE_DONE)
    {
        std::cerr << "Error inserting data: " << sqlite3_errmsg(DB) << std::endl;
    }
    else
    {
        std::cout << "Data Inserted Successfully" << std::endl;
    }

    sqlite3_finalize(stmt);
    sqlite3_close(DB);
}

void del(std::string key)
{
    sqlite3 *DB;
    std::string sql = "DELETE FROM SHORTCUTS"
                      "WHERE KEY = " +
                      key + ";";
    int exit = 0;
    exit = sqlite3_open("shortcuts.db", &DB);
    char *messaggeError;
    exit = sqlite3_exec(DB, sql.c_str(), NULL, 0, &messaggeError);

    if (exit != SQLITE_OK)
    {
        std::cerr << "Error Create Table" << std::endl;
        sqlite3_free(messaggeError);
    }
    else
        std::cout << "Data Deleted Successfully" << std::endl;
    sqlite3_close(DB);
}

std::vector<Shortcut> get()
{
    sqlite3 *DB;
    std::vector<Shortcut> shortcuts;

    if (sqlite3_open("shortcuts.db", &DB) != SQLITE_OK)
    {
        std::cerr << "Error opening database: " << sqlite3_errmsg(DB) << std::endl;
        sqlite3_close(DB);
        return shortcuts;
    }

    sqlite3_stmt *stmt;
    const char *sql = "SELECT KEY, PROGRAM, PROGRAM_NAME FROM SHORTCUTS";

    if (sqlite3_prepare_v2(DB, sql, -1, &stmt, nullptr) == SQLITE_OK)
    {
        while (sqlite3_step(stmt) == SQLITE_ROW)
        {
            shortcuts.push_back({
                reinterpret_cast<const char *>(sqlite3_column_text(stmt, 0)),
                reinterpret_cast<const char *>(sqlite3_column_text(stmt, 1)),
                reinterpret_cast<const char *>(sqlite3_column_text(stmt, 2))
            });
        }
        sqlite3_finalize(stmt);
    }
    else
    {
        std::cerr << "Error reading data: " << sqlite3_errmsg(DB) << std::endl;
    }

    sqlite3_close(DB);
    return shortcuts;
}