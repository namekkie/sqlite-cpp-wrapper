/*
 * Database.cpp
 *
 *  Created on: 2025/10/18
 */

#include "Database.h"
#include <sqlite3.h>
#include <stdexcept>
#include "Statement.h"

/**
 * @brief コンストラクタ：SQLite DBを開く
 */
Database::Database(const std::string& path) {
    sqlite3* tmp = nullptr;
    if (sqlite3_open(path.c_str(), &tmp) != SQLITE_OK) {
        throw std::runtime_error("Failed to open database: " + path);
    }
    db_ = tmp;
}

/**
 * @brief デストラクタ：DBを閉じる
 */
Database::~Database() {
    if (db_) sqlite3_close(static_cast<sqlite3*>(db_));
}

/**
 * @brief SQL実行（結果なし）
 */
void Database::execute(const std::string& sql) {
    char* errMsg = nullptr;
    sqlite3_exec(static_cast<sqlite3*>(db_), sql.c_str(), nullptr, nullptr, &errMsg);
    if (errMsg) {
        std::string err = errMsg;
        sqlite3_free(errMsg);
        throw std::runtime_error(err);
    }
}

/**
 * @brief トランザクション制御
 */
void Database::beginTransaction() { execute("BEGIN TRANSACTION;"); }
void Database::commit() { execute("COMMIT;"); }
void Database::rollback() { execute("ROLLBACK;"); }



