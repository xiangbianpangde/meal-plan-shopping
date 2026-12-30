// ============================================================================
// tests/TestDomainAndShopping.cpp - 成员 A 负责的单元测试骨架
// 必测清单（对齐 T2 文档）：
//   1. Ingredient 多态 shelfLife() / substitutable()
//   2. FIFO 出库顺序（先扣最早到期未过期批次）
//   3. 库存不足失败路径（返回 InsufficientStock 且不部分扣减）
//   4. 临期批次识别边界
//   5. 采购清单合并同类项与扣库存
//   6. 空计划失败路径（返回 EmptyPlan）
//   7. 演示数据生成器完整性
// ============================================================================

#include "domain/Ingredient.h"
#include "domain/InventoryBatch.h"
#include "domain/MealPlan.h"
#include "shopping/ShoppingListGenerator.h"

#include <iostream>

int runDomainAndShoppingTests() {
    int failures = 0;

    // 冒烟断言：空计划必须返回 EmptyPlan 错误码
    t2::MealPlan emptyPlan;
    t2::InventoryManager inv;
    t2::StandardShoppingListGenerator gen;
    auto res = gen.generate(emptyPlan, {}, {}, inv, t2::Date{2026, 12, 30}, 3);
    if (res.ok() || res.error.code != t2::ErrorCode::EmptyPlan) {
        std::cerr << "[FAIL] 空计划应返回 ErrorCode::EmptyPlan\n";
        ++failures;
    } else {
        std::cout << "[OK] empty_plan_rejected\n";
    }

    // TODO(A-TEST): 补充 FIFO 扣减顺序断言
    // TODO(A-TEST): 补充库存不足原子回滚断言
    // TODO(A-TEST): 补充临期天数边界断言
    // TODO(A-TEST): 补充清单同类合并与单位一致性断言
    // TODO(A-TEST): 补充 DemoDataGenerator 数量与关系断言

    return failures;
}
