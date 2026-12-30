// ============================================================================
// ui/main.cpp - Qt 应用入口
// @owner: 成员 B（主窗口协调）
// 说明：构建时传 -DBUILD_QT_UI=ON 启用；core 与 tests 不依赖 Qt。
// ============================================================================

#include "MainWindow.h"

#include <QApplication>

int main(int argc, char* argv[]) {
    QApplication app(argc, argv);
    t2ui::MainWindow window;
    window.show();
    return app.exec();
}
