#include "service/DietPlannerService.h"

#include "rules/FeasibilityChain.h"
#include "rules/TopNHeap.h"

namespace t2 {

DietPlannerService::DietPlannerService(IngredientRepository& ingredientRepo,
                                       InventoryRepository& inventoryRepo,
                                       RecipeRepository& recipeRepo,
                                       MealPlanRepository& planRepo,
                                       ShoppingListRepository& listRepo,
                                       UnitOfWork& unitOfWork,
                                       PlannerConfig config)
    : ingredientRepo_(ingredientRepo),
      inventoryRepo_(inventoryRepo),
      recipeRepo_(recipeRepo),
      planRepo_(planRepo),
      listRepo_(listRepo),
      unitOfWork_(unitOfWork),
      config_(std::move(config)) {}

Result<WeeklyPlanOutput> DietPlannerService::generateWeeklyPlanAndShoppingList(
    const GenerateWeeklyPlanInput& /*input*/) {
    // TODO(联调):
    // 1. 从仓储读取食材、批次、菜谱
    // 2. 构建 TagIndex，用 requiredTags 做哈希交集筛选候选菜谱
    // 3. 逐候选调用 FeasibilityChain（至少过滤饮食禁忌）
    // 4. 调用 PreferenceScorer + TopNHeap 选出 Top-N（临期食材加权）
    // 5. 调用 BalancedPlanStrategy 生成一周不重复计划（含同分洗牌与比例约束）
    // 6. 调用 StandardShoppingListGenerator 生成采购清单与临期提示
    // 7. 返回 WeeklyPlanOutput
    return Result<WeeklyPlanOutput>::failure(
        ErrorCode::NotImplemented,
        "TODO(联调): DietPlannerService::generateWeeklyPlanAndShoppingList 尚未实现");
}

Status DietPlannerService::confirmPlanAndDeductStock(const MealPlan& /*plan*/,
                                                    const ShoppingList& /*list*/,
                                                    const Date& /*today*/) {
    // TODO(联调): 通过 unitOfWork_.executeInTransaction(...) 保证
    //             保存计划 + 扣减库存 + 保存采购清单同成功同回滚
    return Status::failure(ErrorCode::NotImplemented,
                           "TODO(联调): DietPlannerService::confirmPlanAndDeductStock 尚未实现");
}

} // namespace t2
