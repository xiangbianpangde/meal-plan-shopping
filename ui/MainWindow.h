#pragma once

// ============================================================================
// ui/MainWindow.h - 主窗口（组装成员 A、B 各自的页面）
// @owner: 成员 B（协调成员 A 页面挂载）
// 硬约束：槽函数只调用 DietPlannerService，严禁在 UI 中写筛选/打分/去重/汇总逻辑。
// ============================================================================

#include <QMainWindow>

namespace t2 {
class DietPlannerService;
}

namespace t2ui {

class MainWindow : public QMainWindow {
    Q_OBJECT
public:
    explicit MainWindow(QWidget* parent = nullptr);
    ~MainWindow() override = default;

private:
    void setupTabs();
    // TODO(UI): 持有并注入 Memory/MySQL Repositories 与 DietPlannerService
};

} // namespace t2ui
