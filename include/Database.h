/*
 * Database.h
 *
 *  Created on: 2025/10/18
 */

#ifndef INCLUDE_DATABASE_H_
#define INCLUDE_DATABASE_H_

#pragma once
#include <string>
#include <vector>
#include "Statement.h"
#include "Row.h"

/**
 * @class Database
 * @brief SQLiteデータベース接続を管理するクラス
 *
 * このクラスはSQLiteデータベースを開き、SQL文の実行や
 * トランザクション管理などを提供します。
 */
class Database {
public:
    /// コンストラクタ - 指定パスのDBを開く
    explicit Database(const std::string& path);

    /// デストラクタ - DB接続をクローズ
    ~Database();

    /// SQLを実行（結果を返さない）
    void execute(const std::string& sql);

    /// SQLを実行（バインド付き）
    template <typename... Args>
    void execute(const std::string& sql, Args... args) {
        Statement stmt(db_, sql);
        stmt.bindAll(args...);
        while (stmt.step()) {} // 結果を無視
    }

    /// SQLを実行して結果行を取得
    template <typename... Args>
    std::vector<Row> query(const std::string& sql, Args... args) {
        Statement stmt(db_, sql);
        stmt.bindAll(args...);
        std::vector<Row> rows;
        while (stmt.step()) {
            rows.push_back(stmt.getRow());
        }
        return rows;
    }

    /// トランザクション制御
    void beginTransaction();
    void commit();
    void rollback();

private:
    void* db_; // sqlite3* をvoid*で隠蔽（ヘッダ軽量化）
};

#endif /* INCLUDE_DATABASE_H_ */
