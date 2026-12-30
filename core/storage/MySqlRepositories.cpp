#include "storage/MySqlRepositories.h"

namespace t2 {

MySqlUnitOfWork::MySqlUnitOfWork(MySqlConfig config) : config_(std::move(config)) {}

Status MySqlUnitOfWork::executeInTransaction(const std::function<Status()>& /*action*/) {
    // TODO(A-9): 接入 MySQL 驱动，执行 START TRANSACTION / COMMIT / ROLLBACK
    return Status::failure(ErrorCode::NotImplemented,
                           "TODO(A-9): MySqlUnitOfWork 尚未接入数据库驱动");
}

} // namespace t2
