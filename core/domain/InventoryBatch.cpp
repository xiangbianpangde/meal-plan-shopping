#include "domain/InventoryBatch.h"

namespace t2 {

bool InventoryBatch::isExpired(const Date& today) const {
    // TODO(A-3): 实现基于 Date 的过期判定（expiryDate < today）
    return expiryDate < today;
}

bool InventoryBatch::isNearExpiry(const Date& today, int /*nearExpiryDays*/) const {
    // TODO(A-3): 使用 Date::daysUntil 计算剩余天数并判断是否在 [0, nearExpiryDays] 内
    (void)today;
    return false;
}

Status InventoryManager::addBatch(const InventoryBatch& batch) {
    // TODO(A-3): 校验 batch.quantity > 0 与 ingredientId > 0
    batches_.push_back(batch);
    return Status::success();
}

double InventoryManager::availableQuantity(IngredientId ingredientId, const Date& today) const {
    // TODO(A-3): 汇总该 ingredientId 所有未过期批次的数量
    double total = 0.0;
    for (const auto& b : batches_) {
        if (b.ingredientId == ingredientId && !b.isExpired(today)) {
            total += b.quantity;
        }
    }
    return total;
}

Status InventoryManager::consumeFifo(IngredientId /*ingredientId*/,
                                     double /*amount*/,
                                     const Date& /*today*/) {
    // TODO(A-3):
    // 1. 校验 amount > 0
    // 2. 筛选目标食材未过期批次，按 expiryDate、id 升序排序
    // 3. 先检查总量是否 >= amount，不够则返回 ErrorCode::InsufficientStock（禁止脏写）
    // 4. 逐批扣减，数量为 0 的批次可移除或保留记录
    return Status::failure(ErrorCode::NotImplemented, "TODO(A-3): InventoryManager::consumeFifo 尚未实现");
}

std::vector<InventoryBatch> InventoryManager::listNearExpiry(const Date& /*today*/,
                                                             int /*nearExpiryDays*/) const {
    // TODO(A-3): 过滤出临期批次并按 expiryDate 升序返回
    return {};
}

} // namespace t2
