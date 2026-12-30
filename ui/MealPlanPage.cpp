#include "MealPlanPage.h"

#include <QLabel>
#include <QVBoxLayout>

namespace t2ui {

MealPlanPage::MealPlanPage(QWidget* parent) : QWidget(parent) {
    auto* layout = new QVBoxLayout(this);
    layout->addWidget(new QLabel(QStringLiteral("TODO(B-UI): 一周饮食计划、饮食规则与 Top-N 推荐区"), this));
}

void MealPlanPage::onGenerateWeeklyPlanClicked() {
    // TODO(B-UI): 收集规则/标签/天数 -> 调用 DietPlannerService
}

void MealPlanPage::onReshuffleClicked() {
    // TODO(B-UI): 更换 shuffleSeed 重新生成同分洗牌结果
}

} // namespace t2ui
