#pragma once

// ============================================================================
// core/common/Error.h - 统一错误契约
// @owner: 共同冻结（成员 A 主写，接口冻结后变更需双方评审）
// 硬约束：core/ 不依赖 Qt；所有可能失败的核心操作返回 Result<T> 或 Status。
// ============================================================================

#include <string>
#include <utility>

namespace t2 {

enum class ErrorCode {
    Ok = 0,
    NotImplemented,       // 骨架占位：尚未填写实现
    InvalidArgument,      // 参数非法（如数量 <= 0、天数非法）
    NotFound,             // 找不到食材/菜谱/批次/计划
    DuplicateEntry,       // 重复录入
    DietRuleViolated,     // 饮食禁忌命中（素食/过敏/低糖）
    InsufficientStock,    // 库存不足且无可用替代品
    DedupFailed,          // 策略组餐去重失败（候选菜谱不足）
    EmptyPlan,            // 空计划异常
    StorageError          // Repository 存储或事务失败
};

struct Error {
    ErrorCode code = ErrorCode::Ok;
    std::string message;
    std::string detail;   // 可选上下文：如命中的菜谱名、缺货食材名

    bool ok() const { return code == ErrorCode::Ok; }

    static Error none() { return {}; }
    static Error make(ErrorCode c, std::string msg, std::string extra = {}) {
        return Error{c, std::move(msg), std::move(extra)};
    }
};

template <typename T>
struct Result {
    T value{};
    Error error{};

    bool ok() const { return error.ok(); }

    static Result<T> success(T val) {
        Result<T> r;
        r.value = std::move(val);
        r.error = Error::none();
        return r;
    }

    static Result<T> failure(ErrorCode code, std::string msg, std::string detail = {}) {
        Result<T> r;
        r.error = Error::make(code, std::move(msg), std::move(detail));
        return r;
    }
};

struct Status {
    Error error{};

    bool ok() const { return error.ok(); }

    static Status success() { return Status{Error::none()}; }
    static Status failure(ErrorCode code, std::string msg, std::string detail = {}) {
        return Status{Error::make(code, std::move(msg), std::move(detail))};
    }
};

} // namespace t2
