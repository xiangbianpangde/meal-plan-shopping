#pragma once

// ============================================================================
// core/storage/MemoryRepositories.h - 内存存储实现（供单测与离线演示）
// @owner: 成员 A
// ============================================================================

#include "storage/Repositories.h"

#include <unordered_map>

namespace t2 {

class MemoryIngredientRepository : public IngredientRepository {
public:
    Result<std::vector<IngredientPtr>> findAll() const override;
    Result<IngredientPtr> findById(IngredientId id) const override;
    Status save(const IngredientPtr& ingredient) override;

private:
    std::unordered_map<IngredientId, IngredientPtr> data_;
};

class MemoryInventoryRepository : public InventoryRepository {
public:
    Result<std::vector<InventoryBatch>> findAllBatches() const override;
    Status saveAllBatches(const std::vector<InventoryBatch>& batches) override;

private:
    std::vector<InventoryBatch> batches_;
};

class MemoryRecipeRepository : public RecipeRepository {
public:
    Result<std::vector<Recipe>> findAll() const override;
    Result<Recipe> findById(RecipeId id) const override;
    Status save(const Recipe& recipe) override;

private:
    std::unordered_map<RecipeId, Recipe> data_;
};

class MemoryMealPlanRepository : public MealPlanRepository {
public:
    Status save(const MealPlan& plan) override;
    Result<std::vector<MealPlan>> findAll() const override;

private:
    std::vector<MealPlan> plans_;
};

class MemoryShoppingListRepository : public ShoppingListRepository {
public:
    Status save(const ShoppingList& list) override;
    Result<std::vector<ShoppingList>> findAll() const override;

private:
    std::vector<ShoppingList> lists_;
};

class MemoryUnitOfWork : public UnitOfWork {
public:
    /// TODO(A-8): 若需要真实回滚能力，可配合仓储快照在失败时恢复
    Status executeInTransaction(const std::function<Status()>& action) override;
};

} // namespace t2
