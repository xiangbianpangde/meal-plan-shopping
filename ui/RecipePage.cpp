#include "RecipePage.h"

#include <QLabel>
#include <QVBoxLayout>

namespace t2ui {

RecipePage::RecipePage(QWidget* parent) : QWidget(parent) {
    auto* layout = new QVBoxLayout(this);
    layout->addWidget(new QLabel(QStringLiteral("TODO(B-UI): 菜谱管理与标签交集筛选区"), this));
}

void RecipePage::onFilterByTagsClicked() {
    // TODO(B-UI): 调用 TagIndex::intersect（禁止拼接 SQL WHERE）
}

void RecipePage::onSaveRecipeClicked() {
    // TODO(B-UI): 校验表单后调用 RecipeRepository::save 并增量更新 TagIndex
}

} // namespace t2ui
