#pragma once

// ============================================================================
// core/rules/DietRule.h - 饮食禁忌规则（策略模式）
// @owner: 成员 B
// 设计动机：每条禁忌是一个独立策略类，新增“低钠/无麸质”只需新增子类，
//           不必修改现有校验链或 Recipe 代码。
// ============================================================================

#include "common/Error.h"
#include "domain/Ingredient.h"
#include "domain/Recipe.h"

#include <memory>
#include <string>
#include <unordered_map>
#include <unordered_set>

namespace t2 {

using IngredientMap = std::unordered_map<IngredientId, IngredientPtr>;

class DietRule {
public:
    virtual ~DietRule() = default;
    virtual std::string name() const = 0;

    /// 校验单道菜谱是否满足该饮食规则；命中禁忌返回 DietRuleViolated
    virtual Status check(const Recipe& recipe, const IngredientMap& ingredients) const = 0;
};

/// 素食规则：禁止出现非素食食材
class VegetarianRule : public DietRule {
public:
    std::string name() const override { return "VegetarianRule"; }
    Status check(const Recipe& recipe, const IngredientMap& ingredients) const override;
};

/// 过敏原规则：禁止出现 allergenTag 命中集合的食材
class AllergyRule : public DietRule {
public:
    explicit AllergyRule(std::unordered_set<std::string> blockedAllergens);

    std::string name() const override { return "AllergyRule"; }
    Status check(const Recipe& recipe, const IngredientMap& ingredients) const override;

private:
    std::unordered_set<std::string> blockedAllergens_;
};

/// 低糖规则：禁止出现 SugarLevel::High 的食材
class LowSugarRule : public DietRule {
public:
    std::string name() const override { return "LowSugarRule"; }
    Status check(const Recipe& recipe, const IngredientMap& ingredients) const override;
};

using DietRulePtr = std::shared_ptr<DietRule>;

} // namespace t2
