#include "calculatorwidget.h"
#include "calculations.h"

#include <iostream>
#include <unordered_map>
#include <optional>
#include <vector>

#include <QApplication>
#include <QMessageBox>
#include <QDir>
#include <QCoreApplication>

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);

    const QString applicationDir = QCoreApplication::applicationDirPath();
    const QStringList tablePaths = {
        QDir(applicationDir).filePath("alloy_table.json"),
        QDir(applicationDir).filePath("../Resources/alloy_table.json"),
        QDir::current().filePath("alloy_table.json")
    };

    std::optional<std::vector<AlloyDefinition>> table;
    for (const QString &tablePath : tablePaths) {
        table = parseAlloyTable(tablePath.toStdString());
        if (table) break;
    }

    if (!table) {
        QMessageBox::critical(nullptr, "Error", "Could not open alloy_table.json");
        return -1;
    }

    CalculatorWidget window(*table);
    window.show();
    return app.exec();
}