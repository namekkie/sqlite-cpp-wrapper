/*
 * Row.h
 *
 *  Created on: 2025/10/18
 */

#ifndef INCLUDE_ROW_H_
#define INCLUDE_ROW_H_

#pragma once
#include <string>
#include <unordered_map>
#include <variant>

/**
 * @class Row
 * @brief SELECT結果の1行分を保持するクラス
 */
class Row {
public:
    explicit Row(void* stmt);

    /**
     * @brief 指定カラム名の値を取得
     * @tparam T 取得したい型（int, double, std::string）
     * @param col カラム名
     */
    template <typename T>
    T get(const std::string& col) const {
        return std::get<T>(values_.at(col));
    }

private:
    std::unordered_map<std::string, std::variant<int, double, std::string, std::nullptr_t>> values_;
};


#endif /* INCLUDE_ROW_H_ */
