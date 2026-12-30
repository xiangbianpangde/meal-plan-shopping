#include "InventoryPage.h"

#include <QLabel>
#include <QVBoxLayout>

namespace t2ui {

InventoryPage::InventoryPage(QWidget* parent) : QWidget(parent) {
    auto* layout = new QVBoxLayout(this);
    layout->addWidget(new QLabel(QStringLiteral("TODO(A-UI): 食材库存与批次表格（含临期高亮）"), this));
}

void InventoryPage::onAddBatchClicked() {
    // TODO(A-UI): 弹出表单 -> 调用核心层 addBatch -> 刷新表格
}

void InventoryPage::onRefreshClicked() {
    // TODO(A-UI): 重新拉取批次列表并渲染
}

} // namespace t2ui
