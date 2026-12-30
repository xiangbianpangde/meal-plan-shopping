# 开题架构图与设计动机

本文档对应 T2 统一验收口径：提供**业务功能清单、类型关系图、执行链图**三张图，并给出设计模式与融合数据结构的答辩回答要点。

## 1. 业务功能清单图

```mermaid
flowchart LR
    Root["T2 日常饮食规划与采购清单"]
    Root --> F1["食材与库存管理"]
    Root --> F2["菜谱与标签管理"]
    Root --> F3["推荐与周计划"]
    Root --> F4["采购与提醒"]

    F1 --> F1a["食材分类树与多态保质期"]
    F1 --> F1b["批次录入与 FIFO 出库"]
    F1 --> F1c["临期与过期判定"]

    F2 --> F2a["菜谱配料需求管理"]
    F2 --> F2b["标签树与哈希交集筛选"]
    F2 --> F2c["饮食禁忌规则配置"]

    F3 --> F3a["偏好加权打分与 Top-N 堆"]
    F3 --> F3b["策略组餐、去重与同分洗牌"]
    F3 --> F3c["可行性责任链（禁忌→库存→替代）"]

    F4 --> F4a["模板方法生成采购清单"]
    F4 --> F4b["扣减可用库存并合并同类"]
    F4 --> F4c["临期食材优先提示"]
```

## 2. 核心类型关系图

```mermaid
classDiagram
    class Ingredient {
        <<abstract>>
        +shelfLife() int
        +substitutable() bool
    }
    Ingredient <|-- Perishable
    Ingredient <|-- Staple
    Ingredient <|-- Condiment

    class DietRule {
        <<interface>>
        +check(recipe, ingredients) Status
    }
    DietRule <|.. VegetarianRule
    DietRule <|.. AllergyRule
    DietRule <|.. LowSugarRule

    class MealPlanComponent {
        <<interface>>
        +collectRecipeIds() vector
    }
    MealPlanComponent <|.. DayPlan
    MealPlanComponent <|.. MealPlan
    MealPlan *-- DayPlan

    class FeasibilityHandler {
        <<abstract>>
        +handle(ctx) Status
    }
    FeasibilityHandler <|-- DietRuleHandler
    FeasibilityHandler <|-- StockCheckHandler
    FeasibilityHandler <|-- SubstituteMatchHandler

    class ShoppingListGenerator {
        <<abstract>>
        +generate(...) Result
        #aggregateNeeds()
        #deductInventory()
        #mergeAndFormat()
        #finalizeList()
    }
    ShoppingListGenerator <|-- StandardShoppingListGenerator

    class MealPlanStrategy {
        <<interface>>
        +generate(...) Result
    }
    MealPlanStrategy <|.. BalancedPlanStrategy

    DietPlannerService --> TagIndex
    DietPlannerService --> PreferenceScorer
    DietPlannerService --> TopNHeap
    DietPlannerService --> DedupChecker
    DietPlannerService --> MealPlanStrategy
    DietPlannerService --> ShoppingListGenerator
    DietPlannerService --> FeasibilityHandler
```

## 3. 核心执行链图

```mermaid
flowchart TD
    A["维护库存/菜谱与标签"] --> B["设置饮食规则与偏好"]
    B --> C["TagIndex 哈希交集筛选候选"]
    C --> D["可行性责任链（禁忌→库存→替代）"]
    D -->|"任一步失败短路"| E["记录失败原因或替代方案"]
    D -->|"通过"| F["PreferenceScorer 加权打分（含临期加权）"]
    F --> G["TopNHeap 最小堆选出 Top-N"]
    G --> H["BalancedPlanStrategy 同分洗牌 + 去重 + 比例约束"]
    H -->|"候选不足且严格去重"| F1["返回 ErrorCode::DedupFailed"]
    H -->|"生成成功"| I["StandardShoppingListGenerator 汇总→扣库存→合并"]
    I --> J["输出采购清单与临期优先提示"]
    J --> K["UnitOfWork 事务扣减库存并保存记录"]
```

## 4. 设计模式动机（不用会多改哪些类？）

| 设计模式 | 落点类 | 不用它会多改哪些类？ |
| :--- | :--- | :--- |
| 策略模式 | `DietRule`、`MealPlanStrategy` | 新增“无麸质”禁忌或“省钱”组餐规则时，必须同时改 `FeasibilityChain`、`Recipe`、`DietPlannerService` 中的 `if/switch` 分支。 |
| 组合模式 | `MealPlanComponent` / `DayPlan` / `MealPlan` | 汇总需求与导出清单时，必须为“单日计划”和“一周计划”各写一套遍历逻辑，改需求字段要同步改两处。 |
| 责任链模式 | `FeasibilityHandler` | 禁忌、库存、替代挤在一个巨型函数里，无法按需调整顺序或单独插入“预算校验”节点，也难做短路单测。 |
| 模板方法 | `ShoppingListGenerator` | 新增“按超市货架分区输出”清单时，不得不复制粘贴需求汇总、库存扣减和同类合并三段代码。 |

## 5. 融合数据结构动机（不用它业务上会多慢/多难写？）

| 融合数据结构 | 业务用途 | 不用它的代价 |
| :--- | :--- | :--- |
| 标签树 + 哈希交集（`TagTree` / `TagIndex`） | 多标签组合筛选菜谱 | 每次筛选都要遍历全量菜谱比对标签列表，或者把逻辑拼进 SQL `WHERE` 字符串，违反分层约束且查询变慢。 |
| 偏好加权 + Top-N 最小堆（`PreferenceScorer` / `TopNHeap`） | 提取最适合本周的前 N 道菜谱 | 对全部 M 道菜谱做全量排序复杂度 `O(M log M)`；用容量 N 的最小堆只需 `O(M log N)`，适合菜谱库扩大后持续筛选。 |
| 去重集合 + 同分洗牌（`DedupChecker` / `shuffleTieGroups`） | 保证一周不重样且每周有新鲜感 | 全表扫描判重复杂度 `O(k²)` 且容易漏判；不按同分分段洗牌会让推荐结果永远僵化在同一批菜谱上。 |
