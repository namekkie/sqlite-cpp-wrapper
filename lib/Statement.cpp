/*
 * Statement.cpp
 *
 *  Created on: 2025/10/18
 */


#include "Statement.h"
#include <sqlite3.h>
#include <stdexcept>

/**
 * @brief コンストラクタ：SQL文をプリペア
 */
Statement::Statement(void* db, const std::string& sql) {
    sqlite3_stmt* tmp = nullptr;
    if (sqlite3_prepare_v2(static_cast<sqlite3*>(db), sql.c_str(), -1, &tmp, nullptr) != SQLITE_OK) {
        throw std::runtime_error("Failed to prepare SQL: " + sql);
    }
    stmt_ = tmp;
}

/**
 * @brief デストラクタ：ステートメント解放
 */
Statement::~Statement() {
    if (stmt_) sqlite3_finalize(static_cast<sqlite3_stmt*>(stmt_));
}

/**
 * @brief 値をバインド
 */
void Statement::bind(int idx, int value) {
    sqlite3_bind_int(static_cast<sqlite3_stmt*>(stmt_), idx, value);
}
void Statement::bind(int idx, double value) {
    sqlite3_bind_double(static_cast<sqlite3_stmt*>(stmt_), idx, value);
}
void Statement::bind(int idx, const std::string& value) {
    sqlite3_bind_text(static_cast<sqlite3_stmt*>(stmt_), idx, value.c_str(), -1, SQLITE_TRANSIENT);
}

/**
 * @brief ステートメントを1ステップ実行
 */
bool Statement::step() {
    return sqlite3_step(static_cast<sqlite3_stmt*>(stmt_)) == SQLITE_ROW;
}

/**
 * @brief 現在の行データをRowオブジェクトに変換
 */
Row Statement::getRow() {
    return Row(stmt_);
}


