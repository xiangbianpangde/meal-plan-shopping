#include "domain/MealPlan.h"

namespace t2 {

void DayPlan::addMeal(MealSlot slot, RecipeId recipeId) {
    // TODO(A-6): 可选校验同一 mealSlot 是否允许重复
    meals_.push_back(PlannedMeal{slot, recipeId});
}

std::vector<RecipeId> DayPlan::collectRecipeIds() const {
    // TODO(A-6): 返回当天所有菜谱 ID
    std::vector<RecipeId> ids;
    ids.reserve(meals_.size());
    for (const auto& m : meals_) {
        ids.push_back(m.recipeId);
    }
    return ids;
}

bool DayPlan::isEmpty() const {
    return meals_.empty();
}

void MealPlan::addDay(const DayPlan& day) {
    days_.push_back(day);
}

std::vector<RecipeId> MealPlan::collectRecipeIds() const {
    // TODO(A-6): 递归汇总所有 DayPlan 的 recipeId
    std::vector<RecipeId> ids;
    for (const auto& d : days_) {
        auto sub = d.collectRecipeIds();
        ids.insert(ids.end(), sub.begin(), sub.end());
    }
    return ids;
}

bool MealPlan::isEmpty() const {
    for (const auto& d : days_) {
        if (!d.isEmpty()) return false;
    }
    return true;
}

} // namespace t2
