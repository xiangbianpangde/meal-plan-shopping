#pragma once

// ============================================================================
// ui/MealPlanPage.h - 一周饮食计划与推荐页面
// @owner: 成员 B
// 职责：设置饮食规则、偏好标签、生成参数，展示 Top-N 推荐与一周不重复计划。
// ============================================================================

#include <QWidget>

namespace t2ui {

class MealPlanPage : public QWidget {
    Q_OBJECT
public:
    explicit MealPlanPage(QWidget* parent = nullptr);

private slots:
    void onGenerateWeeklyPlanClicked();
    void onReshuffleClicked();
};

} // namespace t2ui
