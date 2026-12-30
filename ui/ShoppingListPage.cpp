#include "ShoppingListPage.h"

#include <QLabel>
#include <QVBoxLayout>

namespace t2ui {

ShoppingListPage::ShoppingListPage(QWidget* parent) : QWidget(parent) {
    auto* layout = new QVBoxLayout(this);
    layout->addWidget(new QLabel(QStringLiteral("TODO(A-UI): 采购清单与临期提醒展示区"), this));
}

void ShoppingListPage::onGenerateClicked() {
    // TODO(A-UI): 调用 DietPlannerService::generateWeeklyPlanAndShoppingList
}

void ShoppingListPage::onConfirmPurchaseClicked() {
    // TODO(A-UI): 调用 DietPlannerService::confirmPlanAndDeductStock（事务扣库存）
}

} // namespace t2ui
