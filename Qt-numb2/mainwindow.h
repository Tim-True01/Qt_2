#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QLineEdit>

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private:
    QLineEdit *display;

    QString currentInput;
    QString pendingOperator;

    double firstNumber;

    bool startNewNumber;
    bool errorState;

    void createInterface();

    void addDigit(const QString &digit);
    void chooseOperation(const QString &operation);
    void calculateResult();

    void clearCalculator();
    void deleteLastSymbol();
    void changeSign();
    void addDecimalPoint();

    double getCurrentNumber() const;
    void updateDisplay();
};

#endif // MAINWINDOW_H