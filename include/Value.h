/*
 * Value.h
 *
 *  Created on: 2025/10/18
 */

#ifndef INCLUDE_VALUE_H_
#define INCLUDE_VALUE_H_

#pragma once
#include <variant>
#include <string>

/**
 * @brief SQLiteで扱う汎用値型
 */
using Value = std::variant<int, double, std::string, std::nullptr_t>;



#endif /* INCLUDE_VALUE_H_ */
