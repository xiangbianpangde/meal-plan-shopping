#pragma once

// ============================================================================
// core/rules/PreferenceScorer.h - 融合点 05：偏好加权打分器
// @owner: 成员 B
// 打分因子（配置化权重来自 PlannerConfig::weights）：
//   - 命中偏好标签加分
//   - 使用临期食材加分（临期食材优先推荐）
//   - 近期已做过菜谱降权
//   - 低成本加分
// ============================================================================

#include "common/Config.h"
#include "common/Types.h"
#include "domain/Recipe.h"

#include <string>
#include <unordered_set>
#include <vector>

namespace t2 {

struct ScoredRecipe {
    RecipeId recipeId = 0;
    double score = 0.0;
};

struct ScoringContext {
    std::unordered_set<std::string> favoriteTags;
    std::unordered_set<IngredientId> nearExpiryIngredientIds;
    std::unordered_set<RecipeId> recentHistoryIds;
    PreferenceWeights weights{};
};

class PreferenceScorer {
public:
    /// TODO(B-4): 对单道菜谱计算加权总分
    double score(const Recipe& recipe, const ScoringContext& ctx) const;

    /// TODO(B-4): 批量打分，返回候选分数列表，供 TopNHeap 提取前 N 名
    std::vector<ScoredRecipe> scoreAll(const std::vector<Recipe>& candidates,
                                       const ScoringContext& ctx) const;
};

} // namespace t2
