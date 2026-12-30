#pragma once

// ============================================================================
// core/domain/InventoryBatch.h - 食材库存批次与 FIFO 出库管理
// @owner: 成员 A
// 单测重点：FIFO 先进先出（按 expiryDate 升序）、库存不足、临期判定。
// ============================================================================

#include "common/Error.h"
#include "common/Types.h"

#include <string>
#include <vector>

namespace t2 {

struct InventoryBatch {
    BatchId id = 0;
    IngredientId ingredientId = 0;
    std::string batchCode;
    double quantity = 0.0;
    Date purchasedDate{};
    Date expiryDate{};

    /// TODO(A-3): 判断在 today 时是否已过期
    bool isExpired(const Date& today) const;

    /// TODO(A-3): 判断在 today 时是否临期（0 <= 剩余天数 <= nearExpiryDays）
    bool isNearExpiry(const Date& today, int nearExpiryDays) const;
};

/// 某一种或全部食材的批次库存视图（线性表 + FIFO 规则）
class InventoryManager {
public:
    /// TODO(A-3): 新增批次并校验数量 > 0
    Status addBatch(const InventoryBatch& batch);

    /// TODO(A-3): 查询指定食材当前未过期的可用总库存
    double availableQuantity(IngredientId ingredientId, const Date& today) const;

    /// TODO(A-3): 按 FIFO（优先扣最早到期且未过期的批次）扣减库存
    /// 失败路径：库存不足时必须返回 ErrorCode::InsufficientStock 且不得部分扣减（保证原子性）
    Status consumeFifo(IngredientId ingredientId, double amount, const Date& today);

    /// TODO(A-3): 列出所有临期批次，供偏好推荐加权与 UI 临期优先提示
    std::vector<InventoryBatch> listNearExpiry(const Date& today, int nearExpiryDays) const;

    const std::vector<InventoryBatch>& allBatches() const { return batches_; }
    void replaceAll(std::vector<InventoryBatch> batches) { batches_ = std::move(batches); }

private:
    std::vector<InventoryBatch> batches_;
};

} // namespace t2
