#include "calculatorwidget.h"
#include "ui_calculatorwidget.h"
#include "hutils.h"

#include <QCompleter>
#include <QGraphicsView>
#include <QGraphicsScene>
#include <QCheckBox>

// removes the console color codes
static QString clean(const std::string &text) {
    return QString::fromStdString(text);
}

static void showIcon(QGraphicsView *view, const QString &name) {
    const QString file = ":/" + name.toLower().replace(' ', '_') + ".png";
    if (!view->scene()) view->setScene(new QGraphicsScene(view));
    view->scene()->clear();

    QPixmap image(file);
    if (image.isNull()) return;   // no icon for this name
    image = image.scaled(view->width() - 8, view->height() - 8,
                         Qt::KeepAspectRatio, Qt::FastTransformation);
    view->scene()->addPixmap(image);
    view->scene()->setSceneRect(image.rect());
}

CalculatorWidget::CalculatorWidget(std::vector<AlloyDefinition> table, QWidget *parent)
    : QWidget(parent), ui(new Ui::CalculatorWidget), alloys(std::move(table))
{
    ui->setupUi(this);

    setWindowTitle("Vintage Story Alloy Calculator");
    setWindowIcon(QIcon(":/app.ico"));
    setWindowFlag(Qt::WindowMaximizeButtonHint, false);
    setFixedSize(size());

    ui->onTop->setText("Always on top");
    connect(ui->onTop, &QCheckBox::toggled, this, [this](bool checked) {
        setWindowFlag(Qt::WindowStaysOnTopHint, checked);
        show();
    });

    QStringList words;
    for (const auto &alloy : alloys) {
        words << clean(alloy.name);
        for (const auto &alias : alloy.aliases) words << QString::fromStdString(alias);
    }
    auto *completer = new QCompleter(words, this);
    completer->setCaseSensitivity(Qt::CaseInsensitive);
    completer->setFilterMode(Qt::MatchContains);
    ui->lineEdit->setCompleter(completer);

    ui->horizontalSlider_3->setEnabled(false);   // 3rd metal is whatever is left
    ui->horizontalSlider_3->setRange(0, 100);

    connect(ui->lineEdit, &QLineEdit::textChanged, this, &CalculatorWidget::selectAlloy);
    connect(ui->horizontalSlider_2, &QSlider::valueChanged, this, [this] { recalculate(); });
    connect(ui->horizontalSlider, &QSlider::valueChanged, this, [this] { recalculate(); });
    connect(ui->ingotSpin, &QSpinBox::valueChanged, this, [this] { recalculate(); });

    if (!alloys.empty()) selectAlloy(clean(alloys[0].name));
}

CalculatorWidget::~CalculatorWidget() { delete ui; }

void CalculatorWidget::selectAlloy(const QString &text)
{
    for (int i = 0; i < static_cast<int>(alloys.size()); i++) {
        bool match = clean(alloys[i].name).compare(text, Qt::CaseInsensitive) == 0;
        for (const auto &alias : alloys[i].aliases)
            match = match || QString::fromStdString(alias).compare(text, Qt::CaseInsensitive) == 0;
        if (!match) continue;

        current = -1;   // pause recalculating while the sliders change
        const auto &c = alloys[i].component;
        const int third_min = 100 - c[0].max - c[1].max;
        const int third_max = 100 - c[0].min - c[1].min;
        ui->label_13->setText(QString("<span style='color: %1; font-weight: bold;'>%2</span>").arg(alloys[i].color).arg(alloys[i].name));
        ui->label_9->setText(QString("<span style='color: %1; font-weight: bold;'>%2</span>").arg(c[0].color).arg(clean(c[0].metal)));
        ui->label_7->setText(QString("<span style='color: %1; font-weight: bold;'>%2</span>").arg(c[1].color).arg(clean(c[1].metal)));
        ui->label_11->setText(QString("<span style='color: %1; font-weight: bold;'>%2</span>").arg(c[2].color).arg(clean(c[2].metal)));
        const bool hasSecond = !clean(c[1].metal).isEmpty();
        const bool hasThird = !clean(c[2].metal).isEmpty();
        ui->metal_bits_icon_2->setVisible(hasSecond);
        ui->label_7->setVisible(hasSecond);
        ui->horizontalSlider->setVisible(hasSecond);
        ui->label_8->setVisible(hasSecond);
        ui->metal_bits_icon_3->setVisible(hasThird);
        ui->label_11->setVisible(hasThird);
        ui->horizontalSlider_3->setVisible(hasThird);
        ui->label_12->setVisible(hasThird);
        ui->label_9->setVisible(hasThird);

        if(hasThird) {
            ui->horizontalSlider_2->setEnabled(true);
            ui->horizontalSlider_2->setRange(c[0].min, c[0].max);
            ui->horizontalSlider_2->setValue(c[0].min);
        }
        else {
            ui->horizontalSlider_2->setRange(0, 100);
            ui->horizontalSlider_2->setValue(100);
            ui->horizontalSlider_2->setEnabled(false);
        }
        ui->horizontalSlider->setRange(c[1].min, c[1].max);
        ui->horizontalSlider->setValue(c[1].min);
        ui->horizontalSlider_3->setRange(third_min, third_max);

        current = i;
        showIcon(ui->metal_bits_icon_1, "bits/" + clean(c[0].metal));
        showIcon(ui->metal_bits_icon_2, "bits/" + clean(c[1].metal));
        showIcon(ui->metal_bits_icon_3, "bits/" + clean(c[2].metal));
        showIcon(ui->alloy_result_icon, "ingots/" + clean(alloys[i].name));
        recalculate();
        return;
    }
}

void CalculatorWidget::recalculate()
{
    if(current < 0) return;
    const auto &def = alloys[current];
    const bool single = clean(def.component[2].metal).isEmpty();
    const int p1 = ui->horizontalSlider_2->value();
    const int p2 = ui->horizontalSlider->value();
    const int p3 = 100 - p1 - p2;

    ui->label_10->setText(QString("%1%").arg(p1));
    ui->label_8->setText(QString("%1%").arg(p2));
    ui->label_12->setText(QString("%1%").arg(p3));
    ui->horizontalSlider_3->setValue(p3);
    ui->listWidget->clear();
    ui->label_3->setText("-");
    ui->label_5->setText("-");

    const int maxIngots = calculateMaxIngots(p1, p2);
    if((!single && p3 < 1) || maxIngots < 1) {
        ui->listWidget->addItem("Invalid mix: nothing is left for the 3rd metal.");
        return;
    }
    ui->ingotSpin->blockSignals(true);
    ui->ingotSpin->setMaximum(maxIngots);
    ui->ingotSpin->blockSignals(false);

    const Alloy result = computeAlloy(def, p1, p2, ui->ingotSpin->value());
    ui->label_3->setText(QString::number(result.reqUnits));
    ui->label_5->setText(QString::number(result.reqBits));

    QFont font = ui->listWidget->font();
    font.setPointSize(8);
    ui->listWidget->setFont(font);
    for (const auto &c : result.component) {
        if (c.percent <= 0) continue;
        QString line = QString("%1 (%2%): %3 ore bits")
                           .arg(clean(c.metal)).arg(c.percent).arg(c.bits);
        if (c.stacks.first > 0)
            line += QString(" (%1 x 128 + %2)").arg(c.stacks.first).arg(c.stacks.second);
        ui->listWidget->addItem(line);
    }
}