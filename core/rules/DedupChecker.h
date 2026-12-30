#pragma once

// ============================================================================
// core/rules/DedupChecker.h - 融合点 06：去重集合（保证一周不重复）
// @owner: 成员 B
// 数据结构动机：用哈希集合实现 O(1) 判重，替代全表扫描。
// ============================================================================

#include "common/Types.h"

#include <unordered_set>

namespace t2 {

class DedupChecker {
public:
    /// TODO(B-5): 检查 recipeId 是否已被使用
    bool isUsed(RecipeId recipeId) const;

    /// TODO(B-5): 尝试登记 recipeId；若已存在返回 false，否则插入并返回 true
    bool tryMarkUsed(RecipeId recipeId);

    void reset();
    std::size_t usedCount() const { return used_.size(); }

private:
    std::unordered_set<RecipeId> used_;
};

} // namespace t2
