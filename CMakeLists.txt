cmake_minimum_required(VERSION 3.16)
project(MealPlanShopping VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# 编译警告：尽早暴露未使用的参数与类型隐患
if(MSVC)
    add_compile_options(/W4 /utf-8)
else()
    add_compile_options(-Wall -Wextra -Wpedantic)
endif()

option(BUILD_TESTS "构建核心层单元测试（不依赖 Qt）" ON)
option(BUILD_QT_UI "构建 Qt 界面层（需要本机安装 Qt6 Widgets）" OFF)

# ------------------------------------------------------------------------------
# 核心库：t2_core（硬约束：严禁 include 任何 Qt 头文件）
# ------------------------------------------------------------------------------
add_library(t2_core
    core/domain/Ingredient.cpp
    core/domain/InventoryBatch.cpp
    core/domain/CategoryTree.cpp
    core/domain/Recipe.cpp
    core/domain/MealPlan.cpp
    core/rules/DietRule.cpp
    core/rules/FeasibilityChain.cpp
    core/rules/TagTree.cpp
    core/rules/TagIndex.cpp
    core/rules/PreferenceScorer.cpp
    core/rules/MealPlanStrategy.cpp
    core/rules/DedupChecker.cpp
    core/shopping/ShoppingListGenerator.cpp
    core/storage/MemoryRepositories.cpp
    core/storage/MySqlRepositories.cpp
    core/demo/DemoDataGenerator.cpp
    core/service/DietPlannerService.cpp
)

target_include_directories(t2_core PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/core
)

# ------------------------------------------------------------------------------
# 单元测试：t2_tests（零第三方依赖，直接覆盖 T2 全部单测重点）
# ------------------------------------------------------------------------------
if(BUILD_TESTS)
    enable_testing()
    add_executable(t2_tests
        tests/TestMain.cpp
        tests/TestDomainAndShopping.cpp
        tests/TestRulesAndAlgorithms.cpp
        tests/TestServiceFlow.cpp
    )
    target_link_libraries(t2_tests PRIVATE t2_core)
    add_test(NAME core_unit_tests COMMAND t2_tests)
endif()

# ------------------------------------------------------------------------------
# Qt 适配层：t2_ui（默认 OFF，安装 Qt6 后用 -DBUILD_QT_UI=ON 开启）
# ------------------------------------------------------------------------------
if(BUILD_QT_UI)
    find_package(Qt6 REQUIRED COMPONENTS Widgets)
    set(CMAKE_AUTOMOC ON)
    set(CMAKE_AUTORCC ON)
    set(CMAKE_AUTOUIC ON)

    add_executable(t2_ui
        ui/main.cpp
        ui/MainWindow.cpp
        ui/InventoryPage.cpp
        ui/ShoppingListPage.cpp
        ui/RecipePage.cpp
        ui/MealPlanPage.cpp
    )
    target_link_libraries(t2_ui PRIVATE t2_core Qt6::Widgets)
endif()
