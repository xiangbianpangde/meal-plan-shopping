#pragma once

// ============================================================================
// core/domain/Recipe.h - 菜谱实体（聚合配料需求与标签）
// @owner: 成员 A（与成员 B 共享只读接口）
// ============================================================================

#include "common/Types.h"

#include <string>
#include <vector>

namespace t2 {

/// 单项配料需求
struct RecipeItem {
    IngredientId ingredientId = 0;
    double quantity = 0.0;
    std::string unit;
};

struct Recipe {
    RecipeId id = 0;
    std::string name;
    std::string category;        // 如 "荤菜"、"素菜"、"汤羹"、"主食"
    double estimatedCost = 0.0;
    double baseRating = 3.0;     // 基础评分（1.0~5.0）
    std::vector<RecipeItem> items;
    std::vector<std::string> tags;
    std::string instructions;

    /// TODO(A-5): 判断菜谱是否包含某个标签
    bool hasTag(const std::string& tag) const;

    /// TODO(A-5): 校验菜谱数据合法性（名称非空、至少含一项有效配料）
    bool isValid() const;
};

} // namespace t2
