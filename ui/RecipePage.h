#pragma once

// ============================================================================
// ui/RecipePage.h - 菜谱与标签编辑页面
// @owner: 成员 B
// 职责：新增/编辑菜谱配料与标签，展示标签树和哈希交集筛选结果。
// ============================================================================

#include <QWidget>

namespace t2ui {

class RecipePage : public QWidget {
    Q_OBJECT
public:
    explicit RecipePage(QWidget* parent = nullptr);

private slots:
    void onFilterByTagsClicked();
    void onSaveRecipeClicked();
};

} // namespace t2ui
