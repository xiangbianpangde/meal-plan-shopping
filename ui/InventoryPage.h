#pragma once

// ============================================================================
// ui/InventoryPage.h - 食材库存与批次页面
// @owner: 成员 A
// 职责：展示库存表、新增批次、触发临期筛选；只调用 core 服务接口。
// ============================================================================

#include <QWidget>

namespace t2ui {

class InventoryPage : public QWidget {
    Q_OBJECT
public:
    explicit InventoryPage(QWidget* parent = nullptr);

private slots:
    // TODO(A-UI): 绑定按钮点击，调用 InventoryRepository / DemoDataGenerator
    void onAddBatchClicked();
    void onRefreshClicked();
};

} // namespace t2ui
