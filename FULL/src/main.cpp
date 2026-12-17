#include "calculatorwidget.h"
#include "calculations.h"
#include "hutils.h"

#include <iostream>
#include <unordered_map>

#include <QApplication>
#include <QMessageBox>

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);

    auto table = parseAlloyTable("alloy_table.json");
    if (!table) {
        QMessageBox::critical(nullptr, "Error", "Could not open alloy_table.json");
        return -1;
    }

    CalculatorWidget window(*table);
    window.show();
    return app.exec();
}