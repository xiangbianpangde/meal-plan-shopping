#pragma once

// ============================================================================
// core/shopping/ShoppingListGenerator.h - 采购清单生成（模板方法模式）
// @owner: 成员 A
// 固定流程骨架：汇总需求 → 扣减库存 → 合并同类 → 输出清单
// 设计动机：将不变的生成流程固化在基类 generate()，允许子类扩展“按超市分区输出”
//           或“优先标出临期替换项”。
// ============================================================================

#include "common/Error.h"
#include "common/Types.h"
#include "domain/Ingredient.h"
#include "domain/InventoryBatch.h"
#include "domain/MealPlan.h"
#include "domain/Recipe.h"

#include <string>
#include <unordered_map>
#include <vector>

namespace t2 {

struct ShoppingListItem {
    IngredientId ingredientId = 0;
    std::string ingredientName;
    double needQuantity = 0.0;
    std::string unit;
    bool isUrgent = false;   // 例如：生鲜/无替代缺口
    std::string note;
};

struct ShoppingList {
    ShoppingListId id = 0;
    MealPlanId planId = 0;
    std::vector<ShoppingListItem> items;
    std::vector<std::string> nearExpiryTips; // 临期优先提示
};

class ShoppingListGenerator {
public:
    virtual ~ShoppingListGenerator() = default;

    /// 模板方法：定义不可变的四步流程
    Result<ShoppingList> generate(
        const MealPlan& plan,
        const std::unordered_map<RecipeId, Recipe>& recipes,
        const std::unordered_map<IngredientId, IngredientPtr>& ingredients,
        const InventoryManager& inventory,
        const Date& today,
        int nearExpiryDays) const;

protected:
    /// 步骤 1：汇总计划内所有菜谱的配料需求
    virtual std::unordered_map<IngredientId, double> aggregateNeeds(
        const MealPlan& plan,
        const std::unordered_map<RecipeId, Recipe>& recipes) const;

    /// 步骤 2：扣减当前未过期可用库存，得到净缺口
    virtual std::unordered_map<IngredientId, double> deductInventory(
        const std::unordered_map<IngredientId, double>& rawNeeds,
        const InventoryManager& inventory,
        const Date& today) const;

    /// 步骤 3：合并同类项并补全单位、名称、临期提示
    virtual std::vector<ShoppingListItem> mergeAndFormat(
        const std::unordered_map<IngredientId, double>& netShortages,
        const std::unordered_map<IngredientId, IngredientPtr>& ingredients) const;

    /// 步骤 4：排序与输出后处理（子类可重写为按货架/分类排序）
    virtual ShoppingList finalizeList(
        MealPlanId planId,
        std::vector<ShoppingListItem> items,
        const InventoryManager& inventory,
        const Date& today,
        int nearExpiryDays) const;
};

/// 默认采购清单生成器：按缺口紧急程度与名称排序输出
class StandardShoppingListGenerator : public ShoppingListGenerator {
protected:
    ShoppingList finalizeList(
        MealPlanId planId,
        std::vector<ShoppingListItem> items,
        const InventoryManager& inventory,
        const Date& today,
        int nearExpiryDays) const override;
};

} // namespace t2
