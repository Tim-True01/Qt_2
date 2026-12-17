#include "mainwindow.h"

#include <QPushButton>
#include <QGridLayout>
#include <QVBoxLayout>
#include <QWidget>
#include <QFont>
#include <cmath>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    currentInput = "0";
    pendingOperator = "";
    firstNumber = 0;

    startNewNumber = true;
    errorState = false;

    createInterface();
}

MainWindow::~MainWindow()
{
}

void MainWindow::createInterface()
{
    setWindowTitle("Spider Calculator");
    setFixedSize(360, 560);

    QWidget *central = new QWidget(this);
    central->setStyleSheet("background-color: #101827;");

    QVBoxLayout *mainLayout = new QVBoxLayout(central);
    mainLayout->setContentsMargins(15, 20, 15, 20);
    mainLayout->setSpacing(15);

    display = new QLineEdit("0", central);
    display->setReadOnly(true);
    display->setAlignment(Qt::AlignRight);
    display->setMinimumHeight(90);

    display->setStyleSheet(
        "QLineEdit {"
        "background-color: #17243A;"
        "color: white;"
        "border: 2px solid #E62429;"
        "border-radius: 12px;"
        "padding: 10px;"
        "font-size: 32px;"
        "font-weight: bold;"
        "}"
    );

    mainLayout->addWidget(display);

    QGridLayout *grid = new QGridLayout();
    grid->setSpacing(8);

    QString buttons[5][4] = {
        {"C", "⌫", "^", "÷"},
        {"7", "8", "9", "×"},
        {"4", "5", "6", "−"},
        {"1", "2", "3", "+"},
        {"±", "0", ".", "="}
    };

    for (int row = 0; row < 5; row++)
    {
        for (int column = 0; column < 4; column++)
        {
            QString text = buttons[row][column];

            QPushButton *button = new QPushButton(text, central);
            button->setMinimumSize(65, 65);

            button->setStyleSheet(
                "QPushButton {"
                "background-color: #243B5A;"
                "color: white;"
                "border: 1px solid #41658C;"
                "border-radius: 14px;"
                "font-size: 23px;"
                "font-weight: bold;"
                "}"
                "QPushButton:hover {"
                "background-color: #31577F;"
                "}"
                "QPushButton:pressed {"
                "background-color: #E62429;"
                "}"
            );

            if (text == "+" || text == "−" ||
                text == "×" || text == "÷" ||
                text == "^" || text == "=")
            {
                button->setStyleSheet(
                    "QPushButton {"
                    "background-color: #E62429;"
                    "color: white;"
                    "border: 1px solid #FF5960;"
                    "border-radius: 14px;"
                    "font-size: 23px;"
                    "font-weight: bold;"
                    "}"
                    "QPushButton:hover {"
                    "background-color: #FF4148;"
                    "}"
                    "QPushButton:pressed {"
                    "background-color: #A8141B;"
                    "}"
                );
            }

            if (text == "C" || text == "⌫" || text == "±")
            {
                button->setStyleSheet(
                    "QPushButton {"
                    "background-color: #1261A0;"
                    "color: white;"
                    "border: 1px solid #398BCB;"
                    "border-radius: 14px;"
                    "font-size: 22px;"
                    "font-weight: bold;"
                    "}"
                    "QPushButton:hover {"
                    "background-color: #1979C5;"
                    "}"
                    "QPushButton:pressed {"
                    "background-color: #0B4675;"
                    "}"
                );
            }

            grid->addWidget(button, row, column);

            connect(button, &QPushButton::clicked, this,
                    [this, text]()
            {
                if (text >= "0" && text <= "9")
                {
                    addDigit(text);
                }
                else if (text == ".")
                {
                    addDecimalPoint();
                }
                else if (text == "C")
                {
                    clearCalculator();
                }
                else if (text == "⌫")
                {
                    deleteLastSymbol();
                }
                else if (text == "±")
                {
                    changeSign();
                }
                else if (text == "=")
                {
                    calculateResult();
                }
                else
                {
                    chooseOperation(text);
                }
            });
        }
    }

    mainLayout->addLayout(grid);
    setCentralWidget(central);
}

void MainWindow::addDigit(const QString &digit)
{
    if (errorState)
    {
        clearCalculator();
    }

    if (startNewNumber)
    {
        currentInput = digit;
        startNewNumber = false;
    }
    else
    {
        if (currentInput == "0")
        {
            currentInput = digit;
        }
        else
        {
            currentInput += digit;
        }
    }

    updateDisplay();
}

void MainWindow::addDecimalPoint()
{
    if (errorState)
    {
        clearCalculator();
    }

    if (startNewNumber)
    {
        currentInput = "0.";
        startNewNumber = false;
    }
    else if (!currentInput.contains("."))
    {
        currentInput += ".";
    }

    updateDisplay();
}

void MainWindow::chooseOperation(const QString &operation)
{
    if (errorState)
    {
        return;
    }

    if (!pendingOperator.isEmpty() && !startNewNumber)
    {
        calculateResult();
    }

    firstNumber = getCurrentNumber();
    pendingOperator = operation;
    startNewNumber = true;
}

void MainWindow::calculateResult()
{
    if (pendingOperator.isEmpty() || errorState)
    {
        return;
    }

    double secondNumber = getCurrentNumber();
    double result = 0;

    if (pendingOperator == "+")
    {
        result = firstNumber + secondNumber;
    }
    else if (pendingOperator == "−")
    {
        result = firstNumber - secondNumber;
    }
    else if (pendingOperator == "×")
    {
        result = firstNumber * secondNumber;
    }
    else if (pendingOperator == "÷")
    {
        if (secondNumber == 0)
        {
            currentInput = "Ошибка";
            errorState = true;
            pendingOperator.clear();
            updateDisplay();
            return;
        }

        result = firstNumber / secondNumber;
    }
    else if (pendingOperator == "^")
    {
        result = std::pow(firstNumber, secondNumber);
    }

    if (!std::isfinite(result))
    {
        currentInput = "Ошибка";
        errorState = true;
    }
    else
    {
        if (result == 0)
        {
            result = 0;
        }

        currentInput = QString::number(result, 'g', 12);
    }

    pendingOperator.clear();
    startNewNumber = true;

    updateDisplay();
}

void MainWindow::clearCalculator()
{
    currentInput = "0";
    pendingOperator.clear();
    firstNumber = 0;

    startNewNumber = true;
    errorState = false;

    updateDisplay();
}

void MainWindow::deleteLastSymbol()
{
    if (errorState)
    {
        clearCalculator();
        return;
    }

    if (!startNewNumber && currentInput.length() > 1)
    {
        currentInput.chop(1);

        if (currentInput == "-")
        {
            currentInput = "0";
        }
    }
    else
    {
        currentInput = "0";
    }

    updateDisplay();
}

void MainWindow::changeSign()
{
    if (errorState)
    {
        return;
    }

    double number = getCurrentNumber();
    number = -number;

    currentInput = QString::number(number, 'g', 12);
    startNewNumber = false;

    updateDisplay();
}

double MainWindow::getCurrentNumber() const
{
    return currentInput.toDouble();
}

void MainWindow::updateDisplay()
{
    display->setText(currentInput);
}
