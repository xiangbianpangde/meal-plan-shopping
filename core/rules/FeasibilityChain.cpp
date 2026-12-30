#include "rules/FeasibilityChain.h"

namespace t2 {

Status FeasibilityHandler::handle(FeasibilityContext& ctx) const {
    Status st = process(ctx);
    if (!st.ok()) {
        return st; // 责任链短路
    }
    if (next_) {
        return next_->handle(ctx);
    }
    return Status::success();
}

Status DietRuleHandler::process(FeasibilityContext& ctx) const {
    // TODO(B-2): 逐条调用 ctx.dietRules[i]->check(ctx.recipe, ctx.ingredients)
    //            任一条失败直接短路返回
    (void)ctx;
    return Status::success();
}

Status StockCheckHandler::process(FeasibilityContext& ctx) const {
    // TODO(B-2): 遍历 ctx.recipe.items，比较 inventory.availableQuantity 与需求量
    //            不足则写入 ctx.shortages；若 !ctx.allowSubstitutes 则直接返回 InsufficientStock
    (void)ctx;
    return Status::success();
}

Status SubstituteMatchHandler::process(FeasibilityContext& ctx) const {
    // TODO(B-2): 若 ctx.shortages 非空且 allowSubstitutes==true，尝试在 Ingredient::substitutes()
    //            中找到未过期且库存充足的替代食材并记录到 ctx.usedSubstitutes；
    //            若仍无法满足，返回 InsufficientStock 并附缺货明细
    (void)ctx;
    return Status::success();
}

std::shared_ptr<FeasibilityHandler> buildDefaultFeasibilityChain() {
    auto diet = std::make_shared<DietRuleHandler>();
    auto stock = std::make_shared<StockCheckHandler>();
    auto sub = std::make_shared<SubstituteMatchHandler>();
    diet->setNext(stock);
    stock->setNext(sub);
    return diet;
}

} // namespace t2
