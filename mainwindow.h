#pragma once

#include "calculator.h"

#include <QMainWindow>
#include <QString>
#include <QQueue>

using Number = double;

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    MainWindow(QWidget* parent = nullptr);
    ~MainWindow();

    enum class Operation {
        NO_OPERATION,
        MULTIPLICATION,
        DIVISION,
        SUBTRACTION,
        ADDITION,
        POWER
    };

    QString OpToString(Operation op) const {
        switch(op) {
            case Operation::NO_OPERATION: return QString::fromStdString("");
            case Operation::ADDITION: return QString::fromStdString(" + ");
            case Operation::DIVISION: return QString::fromStdString(" ÷ ");
            case Operation::MULTIPLICATION: return QString::fromStdString(" × ");
            case Operation::SUBTRACTION: return QString::fromStdString(" − ");
            case Operation::POWER: return QString::fromStdString(" ^ ");
        }
    }

    void SetText(const QString& text);
    void AddText(const QString& suffix);
    QString RemoveTrailingZeroes(const QString &text);
    QString NormalizeNumber(const QString &text);
    void SetOperation(MainWindow::Operation op);

private:
    void setupMemoryButtons();
    void setupDigitButtons();
    void displayResult(double result);
    double calculate();

private slots:
    void onDigitButtonClicked(int digit);
    void onBackspaceClicked();
    void onClearClicked();
    void onDivideClicked();
    void onMemoryClearClicked();
    void onMemoryStoreClicked();
    void onMemoryRecallClicked();
    void onAdditionClicked();
    void onSubstractionClicked();
    void onPowerClicked();
    void onMultiplyClicked();
    void onPointlicked();
    void onNegativeClicked();
    void onEqualsClicked();

private:
    Ui::MainWindow* ui;
    Calculator calculator_{};
    Operation operation_{};
    Number active_number_;
    QString formula_;
    QString input_number_;
    Number saved_number_ = 0;
    bool was_save_ = false;
};
