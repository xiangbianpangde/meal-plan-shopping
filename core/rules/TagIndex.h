#pragma once

// ============================================================================
// core/rules/TagIndex.h - 融合点 01：标签 → 菜谱哈希索引与交集筛选
// @owner: 成员 B
// 数据结构动机：不用哈希倒排索引而逐条扫描全部菜谱或拼 SQL，在多标签交集下
//               查询慢且违反“核心筛选不交给 SQL”约束。
// ============================================================================

#include "common/Types.h"
#include "domain/Recipe.h"

#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

namespace t2 {

class TagIndex {
public:
    /// TODO(B-3): 重建全部菜谱的标签倒排索引
    void rebuild(const std::vector<Recipe>& recipes);

    /// TODO(B-3): 增量插入/更新单道菜谱的标签映射
    void indexRecipe(const Recipe& recipe);

    /// TODO(B-3): 查询同时命中 requiredTags 所有标签的菜谱 ID（哈希集合交集，建议从小集合起步）
    /// 边界：requiredTags 为空时返回所有已索引菜谱 ID；任一标签不存在时返回空集。
    std::vector<RecipeId> intersect(const std::vector<std::string>& requiredTags) const;

    /// TODO(B-3): 查询命中任一标签的菜谱 ID（并集）
    std::vector<RecipeId> unite(const std::vector<std::string>& anyTags) const;

private:
    std::unordered_map<std::string, std::unordered_set<RecipeId>> index_;
    std::unordered_set<RecipeId> allRecipeIds_;
};

} // namespace t2
