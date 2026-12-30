#pragma once

// ============================================================================
// core/domain/Ingredient.h - 食材基类与多态子类
// @owner: 成员 A
// 设计动机：用继承+多态替代 enum + 大 switch，新增食材类型只需新增子类。
// ============================================================================

#include "common/Types.h"

#include <memory>
#include <string>
#include <vector>

namespace t2 {

/// 替代食材定义（避免把替代关系塞进菜谱字段）
struct SubstituteOption {
    IngredientId substituteId = 0;
    double conversionRate     = 1.0; // 1 单位原食材等价多少单位替代食材
};

/// 食材抽象基类
class Ingredient {
public:
    Ingredient(IngredientId id,
               std::string name,
               std::string unit,
               std::string categoryPath = "",
               bool isVegetarian = true,
               SugarLevel sugarLevel = SugarLevel::Low,
               std::string allergenTag = "");
    virtual ~Ingredient() = default;

    // 多态接口（T2 核心要求）
    virtual IngredientKind kind() const = 0;
    virtual int shelfLife() const = 0;       // 默认保质期（天）
    virtual bool substitutable() const = 0;  // 是否允许被替代

    // 基础访问器
    IngredientId id() const { return id_; }
    const std::string& name() const { return name_; }
    const std::string& unit() const { return unit_; }
    const std::string& categoryPath() const { return categoryPath_; }
    bool isVegetarian() const { return isVegetarian_; }
    SugarLevel sugarLevel() const { return sugarLevel_; }
    const std::string& allergenTag() const { return allergenTag_; }

    void addSubstitute(const SubstituteOption& option);
    const std::vector<SubstituteOption>& substitutes() const { return substitutes_; }

protected:
    IngredientId id_ = 0;
    std::string name_;
    std::string unit_;
    std::string categoryPath_;
    bool isVegetarian_ = true;
    SugarLevel sugarLevel_ = SugarLevel::Low;
    std::string allergenTag_;
    std::vector<SubstituteOption> substitutes_;
};

/// 生鲜易腐食材（如蔬菜、肉类、蛋奶）
class Perishable : public Ingredient {
public:
    using Ingredient::Ingredient;

    IngredientKind kind() const override { return IngredientKind::Perishable; }
    int shelfLife() const override;      // TODO(A-2): 返回生鲜默认保质期（如 3~7 天或自定义）
    bool substitutable() const override; // TODO(A-2): 根据是否有替代品列表或规则返回
};

/// 主食干货（如大米、面条、土豆）
class Staple : public Ingredient {
public:
    using Ingredient::Ingredient;

    IngredientKind kind() const override { return IngredientKind::Staple; }
    int shelfLife() const override;      // TODO(A-2): 返回主食默认保质期（如 90~365 天）
    bool substitutable() const override; // TODO(A-2): 返回是否可替代
};

/// 调味品（如酱油、盐、白糖、香油）
class Condiment : public Ingredient {
public:
    using Ingredient::Ingredient;

    IngredientKind kind() const override { return IngredientKind::Condiment; }
    int shelfLife() const override;      // TODO(A-2): 返回调味品默认保质期（如 180~720 天）
    bool substitutable() const override; // TODO(A-2): 返回是否可替代
};

using IngredientPtr = std::shared_ptr<Ingredient>;

} // namespace t2
