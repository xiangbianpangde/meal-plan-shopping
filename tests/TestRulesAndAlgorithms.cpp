// ============================================================================
// tests/TestRulesAndAlgorithms.cpp - 成员 B 负责的单元测试骨架
// 必测清单（对齐 T2 文档）：
//   1. 禁忌过滤：VegetarianRule / AllergyRule / LowSugarRule 命中与放行
//   2. 替代匹配：缺货但有可用替代品时通过并记录 usedSubstitutes
//   3. 责任链短路：禁忌命中时不应继续查库存或替代
//   4. 标签交集：多标签交集、空标签、不存在标签
//   5. Top-N 最小堆：顺序降序、淘汰正确、N=0、N > M
//   6. 组餐去重：DedupChecker 保证一周不重复 & 候选不足返回 DedupFailed
//   7. 同分洗牌：不同种子打散同分菜谱且不破坏分数高低顺序
//   8. 比例约束：maxMeatRatio / minVegetableRatio
// ============================================================================

#include "rules/DedupChecker.h"
#include "rules/TagIndex.h"
#include "rules/TopNHeap.h"

#include <iostream>

int runRulesAndAlgorithmsTests() {
    int failures = 0;

    // 冒烟断言：DedupChecker 拒绝重复登记
    t2::DedupChecker dedup;
    if (!dedup.tryMarkUsed(101) || dedup.tryMarkUsed(101)) {
        std::cerr << "[FAIL] DedupChecker 应允许首次插入并拒绝重复插入\n";
        ++failures;
    } else {
        std::cout << "[OK] dedup_checker_basic\n";
    }

    // TODO(B-TEST): 补充 VegetarianRule / AllergyRule / LowSugarRule 命中与放行断言
    // TODO(B-TEST): 补充责任链短路断言
    // TODO(B-TEST): 补充替代品匹配与无替代品缺货断言
    // TODO(B-TEST): 补充 TagIndex::intersect 多标签/空标签/不存在标签断言
    // TODO(B-TEST): 补充 TopNHeap 顺序与淘汰边界断言
    // TODO(B-TEST): 补充 BalancedPlanStrategy 去重、比例约束、DedupFailed 断言
    // TODO(B-TEST): 补充 shuffleTieGroups 洗牌不重复与种子可复现断言

    return failures;
}
