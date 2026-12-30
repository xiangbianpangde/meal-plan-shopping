#pragma once

// ============================================================================
// core/rules/MealPlanStrategy.h - 融合点 06：策略化组餐 + 同分洗牌 + 去重
// @owner: 成员 B
// 设计动机：将组餐规则（均衡/减脂/省钱）抽离为策略接口，同分菜谱使用确定性种子
//           洗牌打散，避免每周排出完全相同的菜谱序列。
// ============================================================================

#include "common/Config.h"
#include "common/Error.h"
#include "domain/MealPlan.h"
#include "rules/DedupChecker.h"
#include "rules/PreferenceScorer.h"

#include <cstdint>
#include <unordered_map>
#include <vector>

namespace t2 {

struct PlanGenerationRequest {
    Date startDate{};
    int days = 7;
    int mealsPerDay = 2;
    std::uint32_t shuffleSeed = 20261230;
    bool strictDedup = true;
    double maxMeatRatio = 0.6;
    double minVegetableRatio = 0.3;
};

class MealPlanStrategy {
public:
    virtual ~MealPlanStrategy() = default;
    virtual std::string name() const = 0;

    /// 从 Top-N 候选中生成一周饮食计划
    /// 失败路径：当 strictDedup=true 且候选数量不足 days*mealsPerDay 时返回 ErrorCode::DedupFailed
    virtual Result<MealPlan> generate(
        const std::vector<ScoredRecipe>& scoredCandidates,
        const std::unordered_map<RecipeId, Recipe>& recipeMap,
        const PlanGenerationRequest& request) const = 0;
};

/// 均衡组餐策略：同分洗牌打散 + 去重集合 + 荤素比例约束
class BalancedPlanStrategy : public MealPlanStrategy {
public:
    std::string name() const override { return "BalancedPlanStrategy"; }

    Result<MealPlan> generate(
        const std::vector<ScoredRecipe>& scoredCandidates,
        const std::unordered_map<RecipeId, Recipe>& recipeMap,
        const PlanGenerationRequest& request) const override;

    /// TODO(B-5): 工具函数——仅在“分数相同”的分段内做 Fisher-Yates / std::shuffle 洗牌
    static void shuffleTieGroups(std::vector<ScoredRecipe>& candidates, std::uint32_t seed);
};

} // namespace t2
