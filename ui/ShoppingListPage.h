#pragma once

// ============================================================================
// ui/ShoppingListPage.h - 采购清单与临期提醒页面
// @owner: 成员 A
// 职责：展示模板方法生成的采购清单、加急缺口与临期食材优先提示。
//       禁止在 UI 中自行合并同类项或扣减库存。
// ============================================================================

#include <QWidget>

namespace t2ui {

class ShoppingListPage : public QWidget {
    Q_OBJECT
public:
    explicit ShoppingListPage(QWidget* parent = nullptr);

private slots:
    void onGenerateClicked();
    void onConfirmPurchaseClicked();
};

} // namespace t2ui
