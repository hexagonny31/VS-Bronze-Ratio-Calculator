#ifndef CALCULATORWIDGET_H
#define CALCULATORWIDGET_H
 
#include "calculations.h"
#include <QWidget>
 
namespace Ui { class CalculatorWidget; }
 
class CalculatorWidget : public QWidget
{
    Q_OBJECT
 
public:
    explicit CalculatorWidget(std::vector<AlloyDefinition> table, QWidget *parent = nullptr);
    ~CalculatorWidget();
 
private:
    void selectAlloy(const QString &text);
    void recalculate();
 
    Ui::CalculatorWidget *ui;
    std::vector<AlloyDefinition> alloys;
    int current = -1;   // index of the selected alloy
};
 
#endif