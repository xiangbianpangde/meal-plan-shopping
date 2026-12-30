#include "rules/DedupChecker.h"

namespace t2 {

bool DedupChecker::isUsed(RecipeId recipeId) const {
    return used_.find(recipeId) != used_.end();
}

bool DedupChecker::tryMarkUsed(RecipeId recipeId) {
    // TODO(B-5): 利用 unordered_set::insert 的返回值 .second 完成 O(1) 判重与登记
    return used_.insert(recipeId).second;
}

void DedupChecker::reset() {
    used_.clear();
}

} // namespace t2
