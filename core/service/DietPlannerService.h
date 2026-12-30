#pragma once

// ============================================================================
// core/service/DietPlannerService.h - 应用服务门面
// @owner: 共同冻结（联调阶段由成员 A、B 协同完善）
// 职责：串联 T2 完整执行链，Qt 槽函数只能调用本类接口，不得直接拼装算法。
// 执行链：
//   标签哈希交集筛选 → 偏好打分 Top-N → 策略组餐+去重 →
//   逐菜谱可行性校验（禁忌→库存→替代责任链）→ 生成采购清单 → 事务扣库存+保存
// ============================================================================

#include "common/Config.h"
#include "common/Error.h"
#include "domain/MealPlan.h"
#include "rules/DietRule.h"
#include "rules/MealPlanStrategy.h"
#include "rules/PreferenceScorer.h"
#include "rules/TagIndex.h"
#include "shopping/ShoppingListGenerator.h"
#include "storage/Repositories.h"

#include <memory>
#include <string>
#include <vector>

namespace t2 {

struct GenerateWeeklyPlanInput {
    Date today{};
    std::vector<std::string> requiredTags;
    std::vector<std::string> favoriteTags;
    std::vector<DietRulePtr> dietRules;
    int days = 7;
    int mealsPerDay = 2;
    std::uint32_t shuffleSeed = 20261230;
    bool strictDedup = true;
};

struct WeeklyPlanOutput {
    MealPlan plan;
    ShoppingList shoppingList;
    std::vector<std::string> feasibilityWarnings; // 如采用的替代品说明
};

class DietPlannerService {
public:
    DietPlannerService(IngredientRepository& ingredientRepo,
                       InventoryRepository& inventoryRepo,
                       RecipeRepository& recipeRepo,
                       MealPlanRepository& planRepo,
                       ShoppingListRepository& listRepo,
                       UnitOfWork& unitOfWork,
                       PlannerConfig config = {});

    void setLogger(LogCallback logger) { logger_ = std::move(logger); }

    /// TODO(联调): 串联完整执行链并产出周计划 + 采购清单
    Result<WeeklyPlanOutput> generateWeeklyPlanAndShoppingList(
        const GenerateWeeklyPlanInput& input);

    /// TODO(联调): 在事务边界内扣减可用库存并保存采购清单
    Status confirmPlanAndDeductStock(const MealPlan& plan, const ShoppingList& list, const Date& today);

private:
    IngredientRepository& ingredientRepo_;
    InventoryRepository& inventoryRepo_;
    RecipeRepository& recipeRepo_;
    MealPlanRepository& planRepo_;
    ShoppingListRepository& listRepo_;
    UnitOfWork& unitOfWork_;
    PlannerConfig config_;
    LogCallback logger_;
};

} // namespace t2
