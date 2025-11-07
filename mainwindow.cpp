#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <calculator.h>

#include <QDebug>
#include <QButtonGroup>

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent), ui(new Ui::MainWindow), operation_(MainWindow::Operation::NO_OPERATION) {
    ui->setupUi(this);
    ui->l_result->setText("0");
    ui->l_memory->setText("");
    ui->l_formula->setText("");

    setupMemoryButtons();
    setupDigitButtons();
}

MainWindow::~MainWindow() {
    delete ui;
}

void MainWindow::setupDigitButtons() {
    QButtonGroup* digitButtons = new QButtonGroup(this);
    digitButtons->addButton(ui->btn_zero, 0);
    digitButtons->addButton(ui->btn_one, 1);
    digitButtons->addButton(ui->btn_two, 2);
    digitButtons->addButton(ui->btn_three, 3);
    digitButtons->addButton(ui->btn_for, 4);
    digitButtons->addButton(ui->btn_five, 5);
    digitButtons->addButton(ui->btn_six, 6);
    digitButtons->addButton(ui->btn_seven, 7);
    digitButtons->addButton(ui->btn_eigth, 8);
    digitButtons->addButton(ui->btn_nine, 9);

    connect(digitButtons, &QButtonGroup::idClicked, this, &MainWindow::onDigitButtonClicked);
    digitButtons->setExclusive(false);
}

void MainWindow::setupMemoryButtons() {
    connect(ui->btn_backspace, &QPushButton::clicked, this, &MainWindow::onBackspaceClicked);
    connect(ui->btn_clear, &QPushButton::clicked, this, &MainWindow::onClearClicked);
    connect(ui->btn_divide, &QPushButton::clicked, this, &MainWindow::onDivideClicked);
    connect(ui->btn_mc, &QPushButton::clicked, this, &MainWindow::onMemoryClearClicked);
    connect(ui->btn_ms, &QPushButton::clicked, this, &MainWindow::onMemoryStoreClicked);
    connect(ui->btn_mr, &QPushButton::clicked, this, &MainWindow::onMemoryRecallClicked);
    connect(ui->btn_plus, &QPushButton::clicked, this, &MainWindow::onAdditionClicked);
    connect(ui->btn_minus, &QPushButton::clicked, this, &MainWindow::onSubstractionClicked);
    connect(ui->btn_power, &QPushButton::clicked, this, &MainWindow::onPowerClicked);
    connect(ui->btn_multiplicate, &QPushButton::clicked, this, &MainWindow::onMultiplyClicked);
    connect(ui->btn_point, &QPushButton::clicked, this, &MainWindow::onPointlicked);
    connect(ui->btn_negative, &QPushButton::clicked, this, &MainWindow::onNegativeClicked);
    connect(ui->btn_equals, &QPushButton::clicked, this, &MainWindow::onEqualsClicked);
}

void MainWindow::onDigitButtonClicked(int digit) {
    QString digit_str = QString::number(digit);
    AddText(digit_str);
}

void MainWindow::SetText(const QString& text) {
    input_number_ = text;
    active_number_ = input_number_.toDouble();
    ui->l_result->setText(input_number_);
}

void MainWindow::AddText(const QString& suffix) {
    auto without_zero = RemoveTrailingZeroes(input_number_.append(suffix));
    input_number_ = NormalizeNumber(without_zero);
    SetText(input_number_);
}

QString MainWindow::RemoveTrailingZeroes(const QString &text) {
    for (qsizetype i = 0; i < text.size(); ++i) {
        if (text[i] != '0') {
            return text.mid(i);
        }
    }
    return "";
}

QString MainWindow::NormalizeNumber(const QString &text) {
    if (text.isEmpty()) {
        return "0";
    }
    if (text.startsWith('.')) {
        return NormalizeNumber("0" + text);
    }
    if (text.startsWith('-')) {
        return "-" + NormalizeNumber(text.mid(1));
    }
    if (text.startsWith('0') && !text.startsWith("0.")) {
        return NormalizeNumber(RemoveTrailingZeroes(text));
    }
    return text;
}

void MainWindow::SetOperation(MainWindow::Operation op) {
    if (operation_ == Operation::NO_OPERATION) {
        calculator_.SetLeftOperand(active_number_);
    } else if (input_number_.isEmpty()) {
        input_number_ = QString::number(active_number_);
    }
    operation_ = op;
    formula_ = input_number_ + OpToString(operation_);
    ui->l_formula->setText(formula_);
    input_number_ = "";
}

void MainWindow::onBackspaceClicked() {
    if (input_number_.isEmpty() || input_number_ == "0") {
        return;
    }
    input_number_.chop(1);
    SetText(input_number_);
}

void MainWindow::onClearClicked() {
    operation_ = Operation::NO_OPERATION;
    ui->l_formula->setText("");
    SetText("0");
}

void MainWindow::onMemoryClearClicked() {
    saved_number_ = 0;
    ui->l_memory->setText("");
    was_save_ = false;
}

void MainWindow::onMemoryStoreClicked() {
    saved_number_ = active_number_;
    ui->l_memory->setText("M");
    input_number_ = "";
    was_save_ = true;
}

void MainWindow::onMemoryRecallClicked() {
    if (was_save_) {
        active_number_ = saved_number_;
        ui->l_result->setText(QString::number(active_number_));
        input_number_ = QString::number(active_number_);
    }
}

void MainWindow::onDivideClicked() {
    SetOperation(Operation::DIVISION);
}

void MainWindow::onAdditionClicked() {
    SetOperation(Operation::ADDITION);
}

void MainWindow::onSubstractionClicked() {
    SetOperation(Operation::SUBTRACTION);
}

void MainWindow::onPowerClicked() {
    SetOperation(Operation::POWER);
}

void MainWindow::onMultiplyClicked() {
    SetOperation(Operation::MULTIPLICATION);
}

void MainWindow::onPointlicked() {
    if (input_number_.contains(".")) {
        return;
    }
    AddText(".");
}

void MainWindow::onEqualsClicked() {
    if (operation_ == Operation::NO_OPERATION) {
        return;
    }

   formula_ += input_number_ + QString::fromStdString(" =");
   ui->l_formula->setText(formula_);

   double expression = calculate();
   active_number_ = expression;
   displayResult(expression);
}

double MainWindow::calculate() {
    double input = input_number_.isEmpty() ? active_number_ : input_number_.toDouble();

    switch (operation_) {
        case Operation::ADDITION: return calculator_.addition(input);
        case Operation::SUBTRACTION: return calculator_.substraction(input);
        case Operation::DIVISION: return calculator_.division(input);
        case Operation::POWER: return calculator_.power(input);
        case Operation::MULTIPLICATION: return calculator_.multiplication(input);
        case Operation::NO_OPERATION: return 0;
        default: return 0;
    }
}

void MainWindow::displayResult(double expression) {
    auto result = QString::number(expression);
    input_number_ = "";
    SetText(result);
    operation_ = Operation::NO_OPERATION;
    ui->l_result->setText(result);
}

void MainWindow::onNegativeClicked() {
    if (input_number_.isEmpty() || input_number_ == "0") {
        return;
    }
    if (input_number_.startsWith('-')) {
        SetText(input_number_.mid(1));
    } else {
        SetText("-" + input_number_);
    }
}
