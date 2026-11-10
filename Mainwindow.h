#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QLineEdit>
#include <QLabel>
#include <QTableWidget>
#include <QPlainTextEdit>
#include <streambuf>
#include <string>
#include "Machine.h"

// sends everything written to std::cout into a QPlainTextEdit
class CoutRedirect : public std::streambuf
{
    QPlainTextEdit* edit;
    std::string line;
    std::streambuf* old;
public:
    explicit CoutRedirect(QPlainTextEdit* e);
    ~CoutRedirect() override;
protected:
    int_type overflow(int_type c) override;
};

class MainWindow : public QMainWindow
{
    Machine machine;
    QLineEdit* pathEdit;
    QLineEdit* startEdit;
    QLabel* pcLabel;
    QTableWidget* regTable;
    QTableWidget* memTable;
    QPlainTextEdit* output;
    CoutRedirect* redirect;
    int prevReg[16];

    void refresh(bool highlightChanges);
    void onBrowse();
    void onLoad();
    void onRun();
    void onReset();
public:
    MainWindow();
    ~MainWindow() override;
};

#endif