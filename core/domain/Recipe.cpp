#include "domain/Recipe.h"

#include <algorithm>

namespace t2 {

bool Recipe::hasTag(const std::string& tag) const {
    // TODO(A-5): 可按需做大小写或去空格归一化
    return std::find(tags.begin(), tags.end(), tag) != tags.end();
}

bool Recipe::isValid() const {
    // TODO(A-5): 检查 name 非空、items 非空且每项 quantity > 0
    return !name.empty() && !items.empty();
}

} // namespace t2
