#include "rules/TagIndex.h"

namespace t2 {

void TagIndex::rebuild(const std::vector<Recipe>& recipes) {
    index_.clear();
    allRecipeIds_.clear();
    for (const auto& r : recipes) {
        indexRecipe(r);
    }
}

void TagIndex::indexRecipe(const Recipe& recipe) {
    // TODO(B-3): 把 recipe.id 写入 allRecipeIds_ 及每个 tag 对应的哈希集合
    allRecipeIds_.insert(recipe.id);
    for (const auto& tag : recipe.tags) {
        index_[tag].insert(recipe.id);
    }
}

std::vector<RecipeId> TagIndex::intersect(const std::vector<std::string>& /*requiredTags*/) const {
    // TODO(B-3):
    // 1. requiredTags 为空时返回 allRecipeIds_
    // 2. 任一 tag 不在 index_ 中立即返回空
    // 3. 将候选集合按 size 升序排序，从最小集合开始做 O(min_size) 哈希探测交集
    return {};
}

std::vector<RecipeId> TagIndex::unite(const std::vector<std::string>& /*anyTags*/) const {
    // TODO(B-3): 合并所有命中 tag 的哈希集合并输出 vector
    return {};
}

} // namespace t2
