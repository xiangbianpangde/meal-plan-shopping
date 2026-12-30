#pragma once

// ============================================================================
// core/rules/FeasibilityChain.h - 菜谱可行性校验（责任链模式）
// @owner: 成员 B
// 固定顺序：禁忌检查 → 库存检查 → 替代品匹配，任一步失败可短路返回。
// ============================================================================

#include "common/Error.h"
#include "domain/InventoryBatch.h"
#include "rules/DietRule.h"

#include <memory>
#include <string>
#include <vector>

namespace t2 {

struct FeasibilityContext {
    const Recipe& recipe;
    const IngredientMap& ingredients;
    const InventoryManager& inventory;
    const std::vector<DietRulePtr>& dietRules;
    Date today{};
    bool allowSubstitutes = true;

    // 链路输出：记录缺货项与采用的替代方案，供采购清单与 UI 展示
    std::vector<std::string> usedSubstitutes;
    std::vector<std::string> shortages;
};

class FeasibilityHandler {
public:
    virtual ~FeasibilityHandler() = default;

    void setNext(std::shared_ptr<FeasibilityHandler> next) { next_ = std::move(next); }
    Status handle(FeasibilityContext& ctx) const;

protected:
    virtual Status process(FeasibilityContext& ctx) const = 0;

private:
    std::shared_ptr<FeasibilityHandler> next_;
};

/// 节点 1：饮食禁忌检查（任一规则命中立即短路返回 DietRuleViolated）
class DietRuleHandler : public FeasibilityHandler {
protected:
    Status process(FeasibilityContext& ctx) const override;
};

/// 节点 2：库存充足检查（记录缺货食材，若 allowSubstitutes=false 则直接短路）
class StockCheckHandler : public FeasibilityHandler {
protected:
    Status process(FeasibilityContext& ctx) const override;
};

/// 节点 3：替代品匹配（对缺货但 substitutable() 的食材查找可用替代品）
class SubstituteMatchHandler : public FeasibilityHandler {
protected:
    Status process(FeasibilityContext& ctx) const override;
};

/// 组装默认责任链：禁忌 → 库存 → 替代
std::shared_ptr<FeasibilityHandler> buildDefaultFeasibilityChain();

} // namespace t2
