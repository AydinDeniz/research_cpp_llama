#include <iostream>
#include <sqlite3.h>
#include <string>

// Class to represent a SQLite database connection
class SQLiteConnection {
public:
    SQLiteConnection(const std::string& filename) : filename_(filename), db_(nullptr) {}

    // Function to open the database connection
    bool open() {
        int rc = sqlite3_open(filename_.c_str(), &db_);
        if (rc) {
            std::cerr << "Cannot open database: " << sqlite3_errmsg(db_) << std::endl;
            return false;
        }
        return true;
    }

    // Function to close the database connection
    void close() {
        sqlite3_close(db_);
    }

    // Function to execute a SQL query
    bool execute(const std::string& query) {
        sqlite3_stmt* stmt;
        int rc = sqlite3_prepare_v2(db_, query.c_str(), -1, &stmt, 0);
        if (rc != SQLITE_OK) {
            std::cerr << "SQL error: " << sqlite3_errmsg(db_) << std::endl;
            return false;
        }

        rc = sqlite3_step(stmt);
        if (rc != SQLITE_DONE) {
            std::cerr << "SQL error: " << sqlite3_errmsg(db_) << std::endl;
            sqlite3_finalize(stmt);
            return false;
        }

        sqlite3_finalize(stmt);
        return true;
    }

    // Function to execute a prepared statement
    bool executePreparedStatement(const std::string& query, const std::string& param) {
        sqlite3_stmt* stmt;
        int rc = sqlite3_prepare_v2(db_, query.c_str(), -1, &stmt, 0);
        if (rc != SQLITE_OK) {
            std::cerr << "SQL error: " << sqlite3_errmsg(db_) << std::endl;
            return false;
        }

        rc = sqlite3_bind_text(stmt, 1, param.c_str(), -1, SQLITE_STATIC);
        if (rc != SQLITE_OK) {
            std::cerr << "SQL error: " << sqlite3_errmsg(db_) << std::endl;
            sqlite3_finalize(stmt);
            return false;
        }

        rc = sqlite3_step(stmt);
        if (rc != SQLITE_DONE) {
            std::cerr << "SQL error: " << sqlite3_errmsg(db_) << std::endl;
            sqlite3_finalize(stmt);
            return false;
        }

        sqlite3_finalize(stmt);
        return true;
    }

    // Function to start a transaction
    bool startTransaction() {
        return execute("BEGIN TRANSACTION");
    }

    // Function to commit a transaction
    bool commitTransaction() {
        return execute("COMMIT");
    }

    // Function to rollback a transaction
    bool rollbackTransaction() {
        return execute("ROLLBACK");
    }

private:
    std::string filename_;
    sqlite3* db_;
};

int main() {
    SQLiteConnection connection("example.db");

    if (connection.open()) {
        // Create a table
        connection.execute("CREATE TABLE IF NOT EXISTS example (id INTEGER PRIMARY KEY, name TEXT)");

        // Start a transaction
        connection.startTransaction();

        // Insert data using a prepared statement
        connection.executePreparedStatement("INSERT INTO example (name) VALUES (?)", "John Doe");

        // Commit the transaction
        connection.commitTransaction();

        connection.close();
    }

    return 0;
}