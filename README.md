# T2 日常饮食规划与采购清单（饮食采购）

本项目解决日常买菜与做饭规划中的两个痛点：一是反复翻库存、容易买重或浪费临期食材；二是排一周菜单时容易撞禁忌、重复菜品或漏算缺口。

仓库已按四层架构与两人无冲突分工搭好完整文件与注释骨架。两位成员只需按 `TODO(A-*)` 与 `TODO(B-*)` 填空实现即可。

## 快速开始

### 1. 构建并运行核心层测试（无需 Qt）

```bash
cmake -S . -B build -DBUILD_TESTS=ON -DBUILD_QT_UI=OFF
cmake --build build
ctest --test-dir build --output-on-failure
```

### 2. 检查分层硬约束

```bash
bash scripts/check_layer_rules.sh
```

脚本会拦截两类违规依赖：`core/` 引入 Qt 头文件、`core/` 反向依赖 `ui/`。

### 3. 开启 Qt 界面构建（安装 Qt6 后）

```bash
cmake -S . -B build-qt -DBUILD_QT_UI=ON
cmake --build build-qt
```

## 目录分层

| 目录 | 分层职责 | 硬约束 |
| :--- | :--- | :--- |
| `core/common/` | 错误契约、值对象、配置阈值、日志回调 | 共同冻结，不依赖 Qt |
| `core/domain/` | 食材层次、批次 FIFO、分类树、菜谱、组合模式计划 | 不依赖 Qt 与存储实现 |
| `core/rules/` | 饮食规则策略、可行性责任链、标签树/哈希交集、偏好打分/Top-N 堆、策略组餐与去重洗牌 | 核心算法全在此层，不交给 SQL |
| `core/shopping/` | 采购清单模板方法（汇总→扣库存→合并→输出） | 不在 UI 拼接清单 |
| `core/storage/` | Repository 抽象接口、事务边界、Memory 与 MySQL 实现 | SQL 只负责持久化，不承担筛选/打分/去重 |
| `core/demo/` | 演示数据生成器 | 支撑单测与答辩演示 |
| `core/service/` | 应用服务门面（串联完整执行链） | Qt 槽唯一允许调用的核心入口 |
| `ui/` | Qt Widgets 适配层 | 槽函数不写业务规则 |
| `tests/` | 零依赖单元测试骨架 | 覆盖 T2 全部单测重点 |
| `docs/` | 两人分工、开题三张图、验收自检表 | 随里程碑同步更新 |

## 常用文档

- 两人分工与 Git 协作：[DIVISION_OF_LABOR.md](docs/DIVISION_OF_LABOR.md)
- 开题三张图与设计动机：[ARCHITECTURE.md](docs/ARCHITECTURE.md)
- 验收与单测自检表：[SELF_CHECK.md](docs/SELF_CHECK.md)
- MySQL 表结构骨架：[schema.sql](sql/schema.sql)
- 配置化比例阈值：[planner_config.json](config/planner_config.json)
