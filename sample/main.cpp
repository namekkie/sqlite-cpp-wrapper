/*
 * main.cpp
 *
 *  Created on: 2025/10/18
 */

#include <iostream>
#include "Database.h"

int main() {
    try {
        Database db("sample.db");

        db.execute("CREATE TABLE IF NOT EXISTS users (id INTEGER PRIMARY KEY, name TEXT, age INTEGER)");

        db.beginTransaction();
        db.execute("INSERT INTO users (name, age) VALUES (?, ?)", "Alice", 24);
        db.execute("INSERT INTO users (name, age) VALUES (?, ?)", "Bob", 30);
        db.commit();

        auto rows = db.query("SELECT id, name, age FROM users");
        for (auto& row : rows) {
            std::cout << row.get<int>("id") << " | "
                      << row.get<std::string>("name") << " | "
                      << row.get<int>("age") << std::endl;
        }
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
    }
}



