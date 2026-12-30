#pragma once

// ============================================================================
// core/domain/CategoryTree.h - 食材分类树
// @owner: 成员 A
// ============================================================================

#include "common/Types.h"

#include <memory>
#include <string>
#include <vector>

namespace t2 {

struct CategoryNode {
    std::string name;
    std::vector<std::shared_ptr<CategoryNode>> children;
    std::vector<IngredientId> ingredientIds;
};

class CategoryTree {
public:
    CategoryTree();

    /// TODO(A-4): 按路径插入食材，例如 "蔬菜/叶菜" 或 "肉蛋/禽肉"
    void insert(const std::string& categoryPath, IngredientId ingredientId);

    /// TODO(A-4): 查询某个分类路径及其所有子分类下的食材 ID
    std::vector<IngredientId> collectByPath(const std::string& categoryPath) const;

    std::shared_ptr<CategoryNode> root() const { return root_; }

private:
    std::shared_ptr<CategoryNode> root_;
};

} // namespace t2
