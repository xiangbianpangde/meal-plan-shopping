#include "shopping/ShoppingListGenerator.h"

namespace t2 {

Result<ShoppingList> ShoppingListGenerator::generate(
    const MealPlan& plan,
    const std::unordered_map<RecipeId, Recipe>& recipes,
    const std::unordered_map<IngredientId, IngredientPtr>& ingredients,
    const InventoryManager& inventory,
    const Date& today,
    int nearExpiryDays) const {
    if (plan.isEmpty()) {
        return Result<ShoppingList>::failure(ErrorCode::EmptyPlan, "饮食计划为空，无法生成采购清单");
    }

    auto rawNeeds = aggregateNeeds(plan, recipes);
    auto netShortages = deductInventory(rawNeeds, inventory, today);
    auto mergedItems = mergeAndFormat(netShortages, ingredients);
    auto list = finalizeList(plan.id, std::move(mergedItems), inventory, today, nearExpiryDays);
    return Result<ShoppingList>::success(std::move(list));
}

std::unordered_map<IngredientId, double> ShoppingListGenerator::aggregateNeeds(
    const MealPlan& /*plan*/,
    const std::unordered_map<RecipeId, Recipe>& /*recipes*/) const {
    // TODO(A-7): 调用 plan.collectRecipeIds()，遍历每道菜谱的 items 并累加需求量
    return {};
}

std::unordered_map<IngredientId, double> ShoppingListGenerator::deductInventory(
    const std::unordered_map<IngredientId, double>& /*rawNeeds*/,
    const InventoryManager& /*inventory*/,
    const Date& /*today*/) const {
    // TODO(A-7): 对每个食材扣除 inventory.availableQuantity(id, today)，仅保留 > 0 的净缺口
    return {};
}

std::vector<ShoppingListItem> ShoppingListGenerator::mergeAndFormat(
    const std::unordered_map<IngredientId, double>& /*netShortages*/,
    const std::unordered_map<IngredientId, IngredientPtr>& /*ingredients*/) const {
    // TODO(A-7): 生成 ShoppingListItem，填名称、单位、是否生鲜加急(isUrgent)
    return {};
}

ShoppingList ShoppingListGenerator::finalizeList(
    MealPlanId planId,
    std::vector<ShoppingListItem> items,
    const InventoryManager& /*inventory*/,
    const Date& /*today*/,
    int /*nearExpiryDays*/) const {
    ShoppingList list;
    list.planId = planId;
    list.items = std::move(items);
    return list;
}

ShoppingList StandardShoppingListGenerator::finalizeList(
    MealPlanId planId,
    std::vector<ShoppingListItem> items,
    const InventoryManager& inventory,
    const Date& today,
    int nearExpiryDays) const {
    // TODO(A-7):
    // 1. 按 isUrgent 优先、ingredientName 字典序排序 items
    // 2. 调用 inventory.listNearExpiry(today, nearExpiryDays) 填充 nearExpiryTips
    return ShoppingListGenerator::finalizeList(planId, std::move(items), inventory, today, nearExpiryDays);
}

} // namespace t2
