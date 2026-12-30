#include "domain/CategoryTree.h"

namespace t2 {

CategoryTree::CategoryTree() : root_(std::make_shared<CategoryNode>()) {
    root_->name = "ROOT";
}

void CategoryTree::insert(const std::string& /*categoryPath*/, IngredientId /*ingredientId*/) {
    // TODO(A-4): 按 '/' 拆分 categoryPath，逐层查找或创建 CategoryNode，最后挂载 ingredientId
}

std::vector<IngredientId> CategoryTree::collectByPath(const std::string& /*categoryPath*/) const {
    // TODO(A-4): 定位目标节点后 DFS 收集该子树下的全部 ingredientId
    return {};
}

} // namespace t2
