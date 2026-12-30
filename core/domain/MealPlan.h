#pragma once

// ============================================================================
// core/domain/MealPlan.h - 饮食计划（组合模式：MealPlan 包含多个 DayPlan）
// @owner: 成员 A
// 设计动机：总计划与单日计划统一实现 MealPlanComponent 接口，汇总配料需求时
//           无需区分“算一天”还是“算一周”。
// ============================================================================

#include "common/Types.h"
#include "domain/Recipe.h"

#include <memory>
#include <string>
#include <vector>

namespace t2 {

/// 组合模式抽象组件
class MealPlanComponent {
public:
    virtual ~MealPlanComponent() = default;
    virtual std::vector<RecipeId> collectRecipeIds() const = 0;
    virtual bool isEmpty() const = 0;
};

struct PlannedMeal {
    MealSlot slot = MealSlot::Lunch;
    RecipeId recipeId = 0;
};

/// 叶子/子容器：单日计划
class DayPlan : public MealPlanComponent {
public:
    explicit DayPlan(int dayIndex = 0) : dayIndex_(dayIndex) {}

    void addMeal(MealSlot slot, RecipeId recipeId);
    const std::vector<PlannedMeal>& meals() const { return meals_; }
    int dayIndex() const { return dayIndex_; }

    std::vector<RecipeId> collectRecipeIds() const override;
    bool isEmpty() const override;

private:
    int dayIndex_ = 0;
    std::vector<PlannedMeal> meals_;
};

/// 组合容器：一周/多天饮食计划
class MealPlan : public MealPlanComponent {
public:
    MealPlanId id = 0;
    std::string name;
    Date startDate{};

    void addDay(const DayPlan& day);
    const std::vector<DayPlan>& days() const { return days_; }

    std::vector<RecipeId> collectRecipeIds() const override;
    bool isEmpty() const override;

private:
    std::vector<DayPlan> days_;
};

} // namespace t2
