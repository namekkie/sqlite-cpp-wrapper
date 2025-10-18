/*
 * Statement.h
 *
 *  Created on: 2025/10/18
 */

#ifndef INCLUDE_STATEMENT_H_
#define INCLUDE_STATEMENT_H_

#pragma once
#include <string>
#include <variant>
#include "Row.h"

/**
 * @class Statement
 * @brief SQLiteプリペアドステートメントを管理するクラス
 */
class Statement {
public:
    Statement(void* db, const std::string& sql);
    ~Statement();

    /// 引数をまとめてバインド
    template <typename T, typename... Args>
    void bindAll(T value, Args... args) {
        bind(++index_, value);
        bindAll(args...);
    }
    void bindAll() {}

    /// SQLiteの型ごとのbind関数
    void bind(int idx, int value);
    void bind(int idx, double value);
    void bind(int idx, const std::string& value);

    /// ステートメント実行
    bool step();

    /// 1行取得
    Row getRow();

private:
    void* stmt_;
    int index_ = 0;
};


#endif /* INCLUDE_STATEMENT_H_ */
