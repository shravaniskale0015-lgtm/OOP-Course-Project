#ifndef OOP_GUI_HELPERS_H
#define OOP_GUI_HELPERS_H

#include <QCheckBox>
#include <QDialog>
#include <QDialogButtonBox>
#include <QDoubleSpinBox>
#include <QFile>
#include <QFormLayout>
#include <QFrame>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QInputDialog>
#include <QLabel>
#include <QLineEdit>
#include <QMessageBox>
#include <QPushButton>
#include <QScrollArea>
#include <QShortcut>
#include <QSpinBox>
#include <QStackedWidget>
#include <QTableWidget>
#include <QTextEdit>
#include <QTextStream>
#include <QVBoxLayout>
#include <QWidget>
#include <QStringList>

#include <algorithm>
#include <exception>
#include <functional>
#include <stdexcept>
#include <string>

namespace guihelpers {
inline QString q(const std::string& value) { return QString::fromStdString(value); }
inline QString money(double amount) { return QString("Rs. %1").arg(amount, 0, 'f', 2); }

inline QLabel* heading(const QString& title) {
    auto* label = new QLabel(title);
    label->setObjectName("heading");
    return label;
}

inline QPushButton* button(const QString& title, bool primary = false) {
    auto* result = new QPushButton(title);
    result->setMinimumHeight(38);
    if (primary) result->setObjectName("primary");
    return result;
}

// Numbered menu buttons preserve the navigation of the terminal application.
inline void menuOption(QWidget* page, QVBoxLayout* list, int number, const QString& label,
                const std::function<void()>& action) {
    auto* choice = button(QString::number(number) + ".  " + label);
    choice->setObjectName("menuOption");
    choice->setMinimumHeight(47);
    list->addWidget(choice);
    QObject::connect(choice, &QPushButton::clicked, page, action);
    auto* shortcut = new QShortcut(QKeySequence(QString::number(number)), page);
    shortcut->setContext(Qt::WidgetWithChildrenShortcut);
    QObject::connect(shortcut, &QShortcut::activated, page, action);
}

// A single operation appears on each page, always with a back button.
struct PageUi {
    QWidget* widget;
    QVBoxLayout* body;
};
inline PageUi operationPage(const QString& title, const QString& backLabel,
                     const std::function<void()>& goBack) {
    auto* page = new QWidget;
    auto* root = new QVBoxLayout(page);
    root->setContentsMargins(40, 30, 40, 35);
    root->setSpacing(18);
    auto* top = new QHBoxLayout;
    top->addWidget(heading(title));
    top->addStretch();
    auto* back = button("Back to " + backLabel);
    top->addWidget(back);
    root->addLayout(top);
    auto* body = new QVBoxLayout;
    body->setSpacing(12);
    root->addLayout(body, 1);
    QObject::connect(back, &QPushButton::clicked, page, goBack);
    auto* escapeKey = new QShortcut(QKeySequence(Qt::Key_Escape), page);
    escapeKey->setContext(Qt::WidgetWithChildrenShortcut);
    QObject::connect(escapeKey, &QShortcut::activated, page, goBack);
    return {page, body};
}

inline void configureTable(QTableWidget* table, const QStringList& headers) {
    table->setColumnCount(headers.size());
    table->setHorizontalHeaderLabels(headers);
    table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    table->setSelectionBehavior(QAbstractItemView::SelectRows);
    table->setSelectionMode(QAbstractItemView::SingleSelection);
    table->setAlternatingRowColors(false);
    table->verticalHeader()->setVisible(false);
    table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    table->setMinimumHeight(190);
}

inline void cell(QTableWidget* table, int row, int column, const QString& value, int id = -1) {
    auto* item = new QTableWidgetItem(value);
    item->setFlags(Qt::ItemIsSelectable | Qt::ItemIsEnabled);
    if (id >= 0) item->setData(Qt::UserRole, id);
    table->setItem(row, column, item);
}

inline void warning(QWidget* parent, const std::exception& error) {
    QMessageBox::warning(parent, "Operation unsuccessful", q(error.what()));
}

} // namespace guihelpers

#endif // OOP_GUI_HELPERS_H
