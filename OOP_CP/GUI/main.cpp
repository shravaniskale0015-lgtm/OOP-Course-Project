#include "MainWindow.h"
#include <QApplication>
#include <QDir>
#include <QMessageBox>
#include <exception>

int main(int argc, char* argv[]) {
    QApplication app(argc, argv);
    app.setApplicationName("Dynamic Pricing & Discount Rule Engine");
    // Resolve the project files even when launched from Qt Creator or a macOS app bundle.
    QDir::setCurrent(QString::fromUtf8(OOP_PROJECT_ROOT));
    try {
        MainWindow window;
        window.show();
        return app.exec();
    } catch (const std::exception& error) {
        QMessageBox::critical(nullptr, "Startup error", QString::fromUtf8(error.what()));
        return 1;
    }
}
