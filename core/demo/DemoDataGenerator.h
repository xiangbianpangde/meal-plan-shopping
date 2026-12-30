#pragma once

// ============================================================================
// core/demo/DemoDataGenerator.h - 演示数据生成器（T2 必做工程补充）
// @owner: 成员 A
// 用途：一键注入食材、批次（含临期批次）、替代关系、菜谱（>= 16 道保证一周不重样）、
//       标签与示例禁忌规则，支撑演示与单元测试。
// ============================================================================

#include "common/Error.h"
#include "storage/Repositories.h"

namespace t2 {

class DemoDataGenerator {
public:
    /// TODO(A-10): 向仓储写入完整演示数据集
    static Status seedAll(IngredientRepository& ingredientRepo,
                          InventoryRepository& inventoryRepo,
                          RecipeRepository& recipeRepo);
};

} // namespace t2
