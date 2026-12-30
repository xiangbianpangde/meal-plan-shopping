#include "rules/MealPlanStrategy.h"

namespace t2 {

void BalancedPlanStrategy::shuffleTieGroups(std::vector<ScoredRecipe>& /*candidates*/,
                                            std::uint32_t /*seed*/) {
    // TODO(B-5): 使用 std::mt19937(seed) 按连续相同 score 的区间 [l, r) 执行 std::shuffle
    //            确保：1) 分数高低的整体顺序不变；2) 同分菜谱被打散且种子可复现。
}

Result<MealPlan> BalancedPlanStrategy::generate(
    const std::vector<ScoredRecipe>& /*scoredCandidates*/,
    const std::unordered_map<RecipeId, Recipe>& /*recipeMap*/,
    const PlanGenerationRequest& /*request*/) const {
    // TODO(B-5):
    // 1. 校验 days > 0 && mealsPerDay > 0
    // 2. 对 scoredCandidates 做同分洗牌（调用 shuffleTieGroups）
    // 3. 使用 DedupChecker 依次挑选不重复菜谱填入 DayPlan
    // 4. 检查荤素比例约束（maxMeatRatio / minVegetableRatio）
    // 5. 若 strictDedup=true 且无法填满，返回 ErrorCode::DedupFailed
    return Result<MealPlan>::failure(ErrorCode::NotImplemented,
                                     "TODO(B-5): BalancedPlanStrategy::generate 尚未实现");
}

} // namespace t2
