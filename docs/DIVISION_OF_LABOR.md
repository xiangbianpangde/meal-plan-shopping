# 两人分工与协作规范

本项目由两名成员并行开发。核心原则是**先冻结公共契约，再按文件归属独立开发**，尽量避免同一文件冲突。

## 总体分工

| 角色 | 主责链路 | 主要目录/文件 | TODO 编号 |
| :--- | :--- | :--- | :--- |
| **成员 A** | 领域建模 · 存储与事务 · 采购清单 | `core/common/`、`core/domain/`、`core/shopping/`、`core/storage/`、`core/demo/`、`sql/schema.sql`、`ui/InventoryPage.*`、`ui/ShoppingListPage.*`、`tests/TestDomainAndShopping.cpp` | `A-1` ~ `A-10`、`A-TEST`、`A-UI` |
| **成员 B** | 饮食规则 · 算法结构 · 组餐推荐 | `core/rules/`、`ui/RecipePage.*`、`ui/MealPlanPage.*`、`ui/MainWindow.*`、`ui/main.cpp`、`tests/TestRulesAndAlgorithms.cpp` | `B-1` ~ `B-5`、`B-TEST`、`B-UI` |
| **共同冻结** | 接口契约与联调门面 | `CMakeLists.txt`、`core/common/Error.h`、`core/common/Types.h`、`core/storage/Repositories.h`、`core/service/DietPlannerService.*`、`tests/TestServiceFlow.cpp` | `联调`、`AB-TEST` |

## 成员 A 任务清单

1. `TODO(A-1)` 完善 `Date`、`Quantity` 值对象与 `PlannerConfig` 校验逻辑。
2. `TODO(A-2)` 完成 `Ingredient` 基类与 `Perishable`、`Staple`、`Condiment` 多态方法及替代列表校验。
3. `TODO(A-3)` 完成 `InventoryManager`：过期/临期判定、FIFO 扣减、库存不足原子失败。
4. `TODO(A-4)` 完成 `CategoryTree` 按路径插入与子树查询。
5. `TODO(A-5)` / `TODO(A-6)` 完善 `Recipe` 校验与 `DayPlan`、`MealPlan` 组合模式汇总。
6. `TODO(A-7)` 完成 `ShoppingListGenerator` 模板方法四步流程与临期提示输出。
7. `TODO(A-8)` / `TODO(A-9)` 完善 `MemoryUnitOfWork` 回滚快照；按需接入 `MySqlRepositories`。
8. `TODO(A-10)` 编写 `DemoDataGenerator`：至少 15~20 种食材、3 组替代关系、临期/过期/正常批次、16 道以上带标签菜谱。
9. `TODO(A-TEST)` 补全 FIFO、库存不足、临期边界、清单合并、空计划与演示数据单测。
10. `TODO(A-UI)` 实现库存表页面与采购清单页面。

## 成员 B 任务清单

1. `TODO(B-1)` 完成 `VegetarianRule`、`AllergyRule`、`LowSugarRule` 策略类（禁止逗号字符串判断）。
2. `TODO(B-2)` 完成可行性责任链（禁忌 → 库存 → 替代），确保禁忌命中时直接短路。
3. `TODO(B-3)` 完成 `TagTree` 标签多叉树与 `TagIndex` 哈希交集筛选（从小集合起步探测）。
4. `TODO(B-4)` 完成 `PreferenceScorer` 加权打分（含临期加权）与 `TopNHeap` 最小堆提取。
5. `TODO(B-5)` 完成 `DedupChecker` 与 `BalancedPlanStrategy`（同分洗牌 + 去重 + 荤素比例约束 + `DedupFailed` 失败路径）。
6. `TODO(B-TEST)` 补全禁忌过滤、责任链短路、替代匹配、标签交集、Top-N 顺序、组餐去重、同分洗牌与比例约束单测。
7. `TODO(B-UI)` 实现菜谱与标签筛选页面、一周饮食计划页面，以及 `MainWindow` 服务注入。

## 建议里程碑与 Tag

| 里程碑 Tag | 达成标准 | 负责 |
| :--- | :--- | :--- |
| `v0.1-skeleton` | 仓库骨架、分层检查脚本、空测试可编译通过 | 初始提交 |
| `v0.2-core-rules` | 成员 A 领域/清单单测全绿；成员 B 规则/算法单测全绿 | A、B 各自完成 |
| `v0.3-service-e2e` | `DietPlannerService` 串联成功；三条失败路径演示通过 | A + B 联调 |
| `v1.0-qt-release` | Qt 四页面接通；验收自检表与开题三张图全部核对完毕 | A + B 终验 |

## Git 协作约定

- 各自开分支：`feat/a-domain-shopping`、`feat/b-rules-planner`。
- 提交前必跑两项命令：`ctest --test-dir build --output-on-failure` 与 `bash scripts/check_layer_rules.sh`。
- 需修改共同冻结的头文件时，先在组内沟通再发单独 PR。
