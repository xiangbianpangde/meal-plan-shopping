#pragma once

// ============================================================================
// core/common/Types.h - 公共值对象、ID 类型、枚举与日志回调接口
// @owner: 共同冻结（成员 A 主写，接口冻结后变更需双方评审）
// ============================================================================

#include <cstdint>
#include <functional>
#include <string>

namespace t2 {

using IngredientId = std::int64_t;
using BatchId      = std::int64_t;
using RecipeId     = std::int64_t;
using TagId        = std::int64_t;
using MealPlanId   = std::int64_t;
using ShoppingListId = std::int64_t;

/// 简化日期值对象（YYYY-MM-DD，支持字典序比较与天数差计算 TODO）
struct Date {
    int year  = 2026;
    int month = 1;
    int day   = 1;

    // TODO(A-1): 实现 toString()、fromString()、daysUntil(const Date&) 以及比较运算符
    bool operator<(const Date& rhs) const {
        if (year != rhs.year) return year < rhs.year;
        if (month != rhs.month) return month < rhs.month;
        return day < rhs.day;
    }
    bool operator==(const Date& rhs) const {
        return year == rhs.year && month == rhs.month && day == rhs.day;
    }
};

/// 数量值对象（避免裸 double 丢失单位语义）
struct Quantity {
    double amount = 0.0;
    std::string unit; // 如 "g"、"ml"、"个"

    // TODO(A-1): 实现 isValid()、isSameUnit() 以及基础加减校验
};

enum class IngredientKind {
    Perishable, // 生鲜易腐
    Staple,     // 主食干货
    Condiment   // 调味品
};

enum class SugarLevel {
    Low,
    Medium,
    High
};

enum class MealSlot {
    Breakfast,
    Lunch,
    Dinner
};

enum class LogLevel {
    Debug,
    Info,
    Warn,
    Error
};

/// 轻量日志回调，core 层不绑定 stdout 或 Qt，由上层注入
using LogCallback = std::function<void(LogLevel level, const std::string& module, const std::string& msg)>;

} // namespace t2
