#pragma once

// ============================================================================
// core/storage/Repositories.h - 存储层抽象接口与事务边界
// @owner: 共同冻结（成员 A 实现 Memory 与 MySQL 版本）
// 硬约束：SQL 不承担标签交集、打分、去重、替代匹配等核心算法。
// ============================================================================

#include "common/Error.h"
#include "domain/Ingredient.h"
#include "domain/InventoryBatch.h"
#include "domain/MealPlan.h"
#include "domain/Recipe.h"
#include "shopping/ShoppingListGenerator.h"

#include <functional>
#include <vector>

namespace t2 {

class IngredientRepository {
public:
    virtual ~IngredientRepository() = default;
    virtual Result<std::vector<IngredientPtr>> findAll() const = 0;
    virtual Result<IngredientPtr> findById(IngredientId id) const = 0;
    virtual Status save(const IngredientPtr& ingredient) = 0;
};

class InventoryRepository {
public:
    virtual ~InventoryRepository() = default;
    virtual Result<std::vector<InventoryBatch>> findAllBatches() const = 0;
    virtual Status saveAllBatches(const std::vector<InventoryBatch>& batches) = 0;
};

class RecipeRepository {
public:
    virtual ~RecipeRepository() = default;
    virtual Result<std::vector<Recipe>> findAll() const = 0;
    virtual Result<Recipe> findById(RecipeId id) const = 0;
    virtual Status save(const Recipe& recipe) = 0;
};

class MealPlanRepository {
public:
    virtual ~MealPlanRepository() = default;
    virtual Status save(const MealPlan& plan) = 0;
    virtual Result<std::vector<MealPlan>> findAll() const = 0;
};

class ShoppingListRepository {
public:
    virtual ~ShoppingListRepository() = default;
    virtual Status save(const ShoppingList& list) = 0;
    virtual Result<std::vector<ShoppingList>> findAll() const = 0;
};

/// 事务边界（扣库存 + 写采购记录必须同成功或同回滚）
class UnitOfWork {
public:
    virtual ~UnitOfWork() = default;
    virtual Status executeInTransaction(const std::function<Status()>& action) = 0;
};

} // namespace t2
