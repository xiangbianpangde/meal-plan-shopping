# 验收自检表（T2 饮食采购）

答辩与里程碑提交前，两位成员逐项勾选核对。

## 分层硬约束

- [ ] `bash scripts/check_layer_rules.sh` 通过（`core/` 无 Qt 依赖、无反向依赖 `ui/`）。
- [ ] `ui/` 槽函数只调用 `DietPlannerService` 与仓储接口，不包含筛选、打分、去重或清单合并代码。
- [ ] `sql/schema.sql` 与 `MySqlRepositories` 不承担标签交集、偏好打分、Top-N 或去重算法。

## 失败路径演示（必做）

- [ ] **禁忌命中**：命中 `VegetarianRule` / `AllergyRule` / `LowSugarRule` 时责任链短路，返回 `ErrorCode::DietRuleViolated`。
- [ ] **库存不足**：缺货且无可用替代品时返回 `ErrorCode::InsufficientStock`，且 FIFO 扣减不得出现部分脏写。
- [ ] **去重失败**：启用 `strictDedup` 且候选菜谱不足时，返回 `ErrorCode::DedupFailed`。
- [ ] **空计划**：对空 `MealPlan` 生成采购清单时，返回 `ErrorCode::EmptyPlan`。

## 单元测试核对清单

- [ ] 成员 A：食材多态 `shelfLife()` / `substitutable()`
- [ ] 成员 A：FIFO 出库顺序与库存不足回滚
- [ ] 成员 A：临期批次天数边界
- [ ] 成员 A：采购清单合并同类项与扣库存
- [ ] 成员 A：演示数据生成器（食材/替代/批次/16+ 菜谱）
- [ ] 成员 B：三大饮食禁忌过滤（禁止逗号字符串判断）
- [ ] 成员 B：替代品匹配与责任链短路
- [ ] 成员 B：标签多叉树展开与哈希交集筛选
- [ ] 成员 B：偏好打分（含临期加权）与 Top-N 最小堆顺序
- [ ] 成员 B：策略组餐去重、同分洗牌不重复、荤素比例约束
- [ ] 联调：完整执行链跑通 + 临期食材优先推荐验证

## 答辩四问准备

随机指一个操作，能说清：
1. 经过哪些层？
2. 用了什么数据结构与设计模式？
3. 失败怎么处理（返回哪个 `ErrorCode`）？
4. 新增一类食材或一条饮食规则只需改几个文件？
