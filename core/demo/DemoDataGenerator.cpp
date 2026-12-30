#include "demo/DemoDataGenerator.h"

namespace t2 {

Status DemoDataGenerator::seedAll(IngredientRepository& /*ingredientRepo*/,
                                  InventoryRepository& /*inventoryRepo*/,
                                  RecipeRepository& /*recipeRepo*/) {
    // TODO(A-10):
    // 1. 创建至少 15~20 种食材（覆盖 Perishable / Staple / Condiment、素/荤、高糖、过敏原）
    // 2. 配置至少 3 组替代关系（如 西兰花 <-> 花菜、白糖 <-> 代糖）
    // 3. 创建多个批次（含临期批次、已过期批次、正常批次，便于验证 FIFO 与临期推荐）
    // 4. 创建至少 16 道带丰富标签的菜谱（支撑 7 天 * 2 餐严格去重与同分洗牌）
    return Status::failure(ErrorCode::NotImplemented,
                           "TODO(A-10): DemoDataGenerator::seedAll 尚未实现");
}

} // namespace t2
