#include "MainWindow.h"

#include "InventoryPage.h"
#include "MealPlanPage.h"
#include "RecipePage.h"
#include "ShoppingListPage.h"

#include <QTabWidget>

namespace t2ui {

MainWindow::MainWindow(QWidget* parent) : QMainWindow(parent) {
    setWindowTitle(QStringLiteral("T2 日常饮食规划与采购清单"));
    resize(1080, 720);
    setupTabs();
}

void MainWindow::setupTabs() {
    auto* tabs = new QTabWidget(this);
    tabs->addTab(new InventoryPage(tabs), QStringLiteral("食材库存"));
    tabs->addTab(new RecipePage(tabs), QStringLiteral("菜谱与标签"));
    tabs->addTab(new MealPlanPage(tabs), QStringLiteral("一周饮食计划"));
    tabs->addTab(new ShoppingListPage(tabs), QStringLiteral("采购清单"));
    setCentralWidget(tabs);
}

} // namespace t2ui
