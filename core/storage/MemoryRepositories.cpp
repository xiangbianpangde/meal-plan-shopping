#include "storage/MemoryRepositories.h"

namespace t2 {

Result<std::vector<IngredientPtr>> MemoryIngredientRepository::findAll() const {
    std::vector<IngredientPtr> out;
    out.reserve(data_.size());
    for (const auto& kv : data_) out.push_back(kv.second);
    return Result<std::vector<IngredientPtr>>::success(std::move(out));
}

Result<IngredientPtr> MemoryIngredientRepository::findById(IngredientId id) const {
    auto it = data_.find(id);
    if (it == data_.end()) {
        return Result<IngredientPtr>::failure(ErrorCode::NotFound, "未找到食材", std::to_string(id));
    }
    return Result<IngredientPtr>::success(it->second);
}

Status MemoryIngredientRepository::save(const IngredientPtr& ingredient) {
    if (!ingredient) {
        return Status::failure(ErrorCode::InvalidArgument, "食材指针为空");
    }
    data_[ingredient->id()] = ingredient;
    return Status::success();
}

Result<std::vector<InventoryBatch>> MemoryInventoryRepository::findAllBatches() const {
    return Result<std::vector<InventoryBatch>>::success(batches_);
}

Status MemoryInventoryRepository::saveAllBatches(const std::vector<InventoryBatch>& batches) {
    batches_ = batches;
    return Status::success();
}

Result<std::vector<Recipe>> MemoryRecipeRepository::findAll() const {
    std::vector<Recipe> out;
    out.reserve(data_.size());
    for (const auto& kv : data_) out.push_back(kv.second);
    return Result<std::vector<Recipe>>::success(std::move(out));
}

Result<Recipe> MemoryRecipeRepository::findById(RecipeId id) const {
    auto it = data_.find(id);
    if (it == data_.end()) {
        return Result<Recipe>::failure(ErrorCode::NotFound, "未找到菜谱", std::to_string(id));
    }
    return Result<Recipe>::success(it->second);
}

Status MemoryRecipeRepository::save(const Recipe& recipe) {
    if (!recipe.isValid()) {
        return Status::failure(ErrorCode::InvalidArgument, "菜谱数据非法", recipe.name);
    }
    data_[recipe.id] = recipe;
    return Status::success();
}

Status MemoryMealPlanRepository::save(const MealPlan& plan) {
    plans_.push_back(plan);
    return Status::success();
}

Result<std::vector<MealPlan>> MemoryMealPlanRepository::findAll() const {
    return Result<std::vector<MealPlan>>::success(plans_);
}

Status MemoryShoppingListRepository::save(const ShoppingList& list) {
    lists_.push_back(list);
    return Status::success();
}

Result<std::vector<ShoppingList>> MemoryShoppingListRepository::findAll() const {
    return Result<std::vector<ShoppingList>>::success(lists_);
}

Status MemoryUnitOfWork::executeInTransaction(const std::function<Status()>& action) {
    // TODO(A-8): 后续可加上失败时回滚库存与采购记录的快照机制
    if (!action) {
        return Status::failure(ErrorCode::InvalidArgument, "事务回调为空");
    }
    return action();
}

} // namespace t2
