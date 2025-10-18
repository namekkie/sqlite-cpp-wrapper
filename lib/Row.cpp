/*
 * Row.cpp
 *
 *  Created on: 2025/10/18
 */


#include "Row.h"
#include <sqlite3.h>

/**
 * @brief SELECT結果の1行を構築
 */
Row::Row(void* stmt) {
    auto s = static_cast<sqlite3_stmt*>(stmt);
    int colCount = sqlite3_column_count(s);
    for (int i = 0; i < colCount; ++i) {
        std::string name = sqlite3_column_name(s, i);
        switch (sqlite3_column_type(s, i)) {
            case SQLITE_INTEGER:
                values_[name] = sqlite3_column_int(s, i);
                break;
            case SQLITE_FLOAT:
                values_[name] = sqlite3_column_double(s, i);
                break;
            case SQLITE_TEXT:
                values_[name] = std::string(reinterpret_cast<const char*>(sqlite3_column_text(s, i)));
                break;
            default:
                values_[name] = nullptr;
        }
    }
}


