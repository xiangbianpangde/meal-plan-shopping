#pragma once

// ============================================================================
// core/storage/MySqlRepositories.h - MySQL 存储实现骨架
// @owner: 成员 A
// 提示：安装 MySQL C API 或 Connector/C++ 后接入真实连接；
//       禁止在此类中使用 SQL 承担标签交集、偏好打分或去重逻辑。
// ============================================================================

#include "storage/Repositories.h"

#include <string>

namespace t2 {

struct MySqlConfig {
    std::string host = "127.0.0.1";
    int port = 3306;
    std::string user = "root";
    std::string password;
    std::string database = "meal_plan_shopping";
};

class MySqlUnitOfWork : public UnitOfWork {
public:
    explicit MySqlUnitOfWork(MySqlConfig config);

    /// TODO(A-9): BEGIN -> 执行 action -> ok 则 COMMIT，否则 ROLLBACK
    Status executeInTransaction(const std::function<Status()>& action) override;

private:
    MySqlConfig config_;
};

// TODO(A-9): 按需实现 MySqlIngredientRepository / MySqlInventoryRepository /
//            MySqlRecipeRepository / MySqlMealPlanRepository / MySqlShoppingListRepository

} // namespace t2
