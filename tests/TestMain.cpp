// ============================================================================
// tests/TestMain.cpp - 轻量级零依赖测试运行器
// @owner: 共同维护
// ============================================================================

#include <iostream>

// 各模块测试入口声明
int runDomainAndShoppingTests();
int runRulesAndAlgorithmsTests();
int runServiceFlowTests();

int main() {
    int failures = 0;
    std::cout << "=== T2 核心层单元测试（骨架阶段） ===\n";
    failures += runDomainAndShoppingTests();
    failures += runRulesAndAlgorithmsTests();
    failures += runServiceFlowTests();

    if (failures == 0) {
        std::cout << "[PASS] 当前已启用用例全部通过（待补全 TODO 用例）。\n";
        return 0;
    }
    std::cout << "[FAIL] 失败用例数: " << failures << "\n";
    return 1;
}
