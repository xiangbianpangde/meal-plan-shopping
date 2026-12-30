#include "rules/DietRule.h"

namespace t2 {

Status VegetarianRule::check(const Recipe& /*recipe*/, const IngredientMap& /*ingredients*/) const {
    // TODO(B-1): 遍历 recipe.items，查询 ingredients；若某食材 !isVegetarian()，
    //            返回 Status::failure(ErrorCode::DietRuleViolated, "命中素食禁忌", 食材名)
    return Status::success();
}

AllergyRule::AllergyRule(std::unordered_set<std::string> blockedAllergens)
    : blockedAllergens_(std::move(blockedAllergens)) {}

Status AllergyRule::check(const Recipe& /*recipe*/, const IngredientMap& /*ingredients*/) const {
    // TODO(B-1): 遍历 recipe.items，若食材 allergenTag() 非空且在 blockedAllergens_ 中命中，
    //            返回 DietRuleViolated（禁止用逗号字符串 find() 判断）
    return Status::success();
}

Status LowSugarRule::check(const Recipe& /*recipe*/, const IngredientMap& /*ingredients*/) const {
    // TODO(B-1): 遍历 recipe.items，若某食材 sugarLevel() == SugarLevel::High，
    //            返回 DietRuleViolated
    return Status::success();
}

} // namespace t2
