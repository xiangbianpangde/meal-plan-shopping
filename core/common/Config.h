#pragma once

// ============================================================================
// core/common/Config.h - 配置化比例阈值（对应 config/planner_config.json）
// @owner: 成员 A（与成员 B 共同核对字段）
// ============================================================================

#include "common/Error.h"

#include <cstdint>
#include <string>

namespace t2 {

struct PreferenceWeights {
    double favoriteTagWeight     = 2.0; // 命中偏好标签加分
    double nearExpiryBonusWeight = 3.0; // 使用临期食材加分
    double historyPenaltyWeight  = 1.5; // 近期做过的菜谱降权
    double costBonusWeight       = 0.5; // 低成本加分
};

struct PlannerConfig {
    int nearExpiryDays     = 3;
    int topNRecommendation = 14;
    int defaultPlanDays    = 7;
    int mealsPerDay        = 2;
    double maxMeatRatio    = 0.6;
    double minVegetableRatio = 0.3;
    std::uint32_t shuffleSeed = 20261230;
    bool allowSubstitutes  = true;
    bool enableStrictDedup = true;
    PreferenceWeights weights{};

    /// TODO(A-1): 从 JSON 文件读取配置（可先写轻量解析，或使用默认值并校验范围）
    static Result<PlannerConfig> loadFromFile(const std::string& /*path*/) {
        PlannerConfig cfg;
        return Result<PlannerConfig>::success(cfg);
    }

    /// TODO(A-1): 校验比例阈值合法性（0 <= ratio <= 1，days > 0，topN > 0）
    Status validate() const {
        if (defaultPlanDays <= 0 || mealsPerDay <= 0 || topNRecommendation <= 0) {
            return Status::failure(ErrorCode::InvalidArgument, "配置天数/餐次/Top-N 必须大于 0");
        }
        return Status::success();
    }
};

} // namespace t2
