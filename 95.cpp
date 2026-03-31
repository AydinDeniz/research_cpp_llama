#include <iostream>
#include <string>
#include <mysql/mysql.h>

// Function to connect to a database and execute a query
void executeQuery(const std::string& host, const std::string& user, const std::string& password, const std::string& database, const std::string& query) {
    // Initialize the MySQL library
    mysql_library_init(0, NULL, NULL);

    // Create a MySQL connection object
    MYSQL* connection = mysql_init(NULL);

    // Connect to the database
    if (!mysql_real_connect(connection, host.c_str(), user.c_str(), password.c_str(), database.c_str(), 0, NULL, 0)) {
        std::cerr << "Error connecting to database: " << mysql_error(connection) << std::endl;
        mysql_close(connection);
        return;
    }

    // Execute the query
    if (mysql_query(connection, query.c_str())) {
        std::cerr << "Error executing query: " << mysql_error(connection) << std::endl;
        mysql_close(connection);
        return;
    }

    // Fetch the query results
    MYSQL_RES* results = mysql_use_result(connection);
    if (results) {
        MYSQL_ROW row;
        while ((row = mysql_fetch_row(results))) {
            for (int i = 0; i < mysql_num_fields(results); i++) {
                std::cout << row[i] << " ";
            }
            std::cout << std::endl;
        }
        mysql_free_result(results);
    }

    // Close the database connection
    mysql_close(connection);

    // Deinitialize the MySQL library
    mysql_library_end();
}

int main() {
    // Get the database credentials and query from the user
    std::string host;
    std::cout << "Enter the host: ";
    std::cin >> host;

    std::string user;
    std::cout << "Enter the user: ";
    std::cin >> user;

    std::string password;
    std::cout << "Enter the password: ";
    std::cin >> password;

    std::string database;
    std::cout << "Enter the database: ";
    std::cin >> database;

    std::string query;
    std::cout << "Enter the query: ";
    std::cin.ignore();
    std::getline(std::cin, query);

    // Execute the query
    executeQuery(host, user, password, database, query);

    return 0;
}