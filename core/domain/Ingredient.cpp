#include "domain/Ingredient.h"

namespace t2 {

Ingredient::Ingredient(IngredientId id,
                       std::string name,
                       std::string unit,
                       std::string categoryPath,
                       bool isVegetarian,
                       SugarLevel sugarLevel,
                       std::string allergenTag)
    : id_(id),
      name_(std::move(name)),
      unit_(std::move(unit)),
      categoryPath_(std::move(categoryPath)),
      isVegetarian_(isVegetarian),
      sugarLevel_(sugarLevel),
      allergenTag_(std::move(allergenTag)) {}

void Ingredient::addSubstitute(const SubstituteOption& option) {
    // TODO(A-2): 避免重复添加同一 substituteId，且校验 conversionRate > 0
    substitutes_.push_back(option);
}

int Perishable::shelfLife() const {
    // TODO(A-2): 根据业务规则返回保质期天数（可改为构造参数传入）
    return 5;
}

bool Perishable::substitutable() const {
    // TODO(A-2): 例如仅当 substitutes_ 非空时可替代
    return !substitutes_.empty();
}

int Staple::shelfLife() const {
    // TODO(A-2): 主食默认保质期
    return 180;
}

bool Staple::substitutable() const {
    // TODO(A-2): 主食替代规则
    return !substitutes_.empty();
}

int Condiment::shelfLife() const {
    // TODO(A-2): 调味品默认保质期
    return 365;
}

bool Condiment::substitutable() const {
    // TODO(A-2): 调味品通常允许替代或按配置决定
    return !substitutes_.empty();
}

} // namespace t2
