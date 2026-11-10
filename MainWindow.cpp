#include "MainWindow.h"
#include <QWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QPushButton>
#include <QFileDialog>
#include <QHeaderView>
#include <QColor>
#include <QFont>
#include <iostream>

// ---------- cout redirect ----------
CoutRedirect::CoutRedirect(QPlainTextEdit* e) : edit(e)
{
    old = std::cout.rdbuf(this);
}
CoutRedirect::~CoutRedirect()
{
    std::cout.rdbuf(old);          // restore the real cout
}
CoutRedirect::int_type CoutRedirect::overflow(int_type c)
{
    if (c == traits_type::eof()) return traits_type::not_eof(c);
    if (c == '\n') {
        edit->appendPlainText(QString::fromStdString(line));
        line.clear();
    } else {
        line += static_cast<char>(c);
    }
    return c;
}

// ---------- helpers ----------
static QString hex2(int v)
{
    return QString::number(v, 16).toUpper().rightJustified(2, '0');
}

static const char* STYLE = R"(
QWidget#root { background: #0D1326; }
QLabel { color: #E8F2FC; background: transparent; }
QLabel#title { color: white; font-size: 24pt; font-weight: bold; }
QLabel#subtitle { color: #7FB2F0; font-size: 10pt; }
QLabel#section { color: #7FB2F0; font-size: 9pt; font-weight: bold; letter-spacing: 2px; }
QLabel#pill { background: #1B2A55; color: #E8F2FC; border: 1px solid #2B7AD6;
              border-radius: 12px; padding: 6px 16px; font-weight: bold; font-size: 11pt; }

QLineEdit { background: #121B36; color: white; border: 1px solid #2B7AD6;
            border-radius: 8px; padding: 8px 12px; font-size: 10pt; }
QLineEdit:focus { border: 1px solid #5FA2F5; }

QPushButton { background: #2B7AD6; color: white; border: none; border-radius: 8px;
              padding: 8px 20px; font-weight: bold; font-size: 10pt; }
QPushButton:hover { background: #3D8DE8; }
QPushButton:pressed { background: #1F63B5; }
QPushButton#browseBtn { background: #1B2A55; border: 1px solid #2B7AD6; }
QPushButton#browseBtn:hover { background: #24376B; }
QPushButton#runBtn { background: #2EAD6B; }
QPushButton#runBtn:hover { background: #38C27C; }
QPushButton#runBtn:pressed { background: #238A55; }
QPushButton#resetBtn { background: #D64545; }
QPushButton#resetBtn:hover { background: #E85A5A; }
QPushButton#resetBtn:pressed { background: #B53636; }

QTableWidget { background: #E8F2FC; alternate-background-color: #C9E0F7; color: #1B2A41;
               gridline-color: #D0D7E2; border: 1px solid #2B7AD6; border-radius: 6px;
               font-family: Consolas, 'Courier New', monospace; font-size: 11pt; }
QHeaderView::section { background: #2B7AD6; color: white; font-weight: bold; border: none;
                       border-right: 1px solid #2468B8; border-bottom: 1px solid #2468B8; padding: 4px; }
QTableCornerButton::section { background: #2B7AD6; border: none; }

QPlainTextEdit { background: #070B18; color: #9AD1FF; border: 1px solid #1E2B52;
                 border-radius: 8px; padding: 8px;
                 font-family: Consolas, 'Courier New', monospace; font-size: 11pt; }
)";

// ---------- window ----------
MainWindow::MainWindow()
{
    for (int i = 0; i < 16; i++) prevReg[i] = 0;

    auto* central = new QWidget;
    central->setObjectName("root");
    auto* root = new QVBoxLayout(central);
    root->setContentsMargins(24, 20, 24, 20);
    root->setSpacing(14);

    auto section = [](const QString& text) {
        auto* l = new QLabel(text);
        l->setObjectName("section");
        return l;
    };

    // ----- header: title on the left, PC badge on the right -----
    auto* header = new QHBoxLayout;
    auto* titleBox = new QVBoxLayout;
    titleBox->setSpacing(0);
    auto* title = new QLabel("VOLE MACHINE");
    title->setObjectName("title");
    auto* subtitle = new QLabel("Machine language simulator");
    subtitle->setObjectName("subtitle");
    titleBox->addWidget(title);
    titleBox->addWidget(subtitle);
    pcLabel = new QLabel("PC: 00");
    pcLabel->setObjectName("pill");
    header->addLayout(titleBox);
    header->addStretch();
    header->addWidget(pcLabel, 0, Qt::AlignVCenter);
    root->addLayout(header);

    // ----- file row -----
    auto* fileRow = new QHBoxLayout;
    fileRow->setSpacing(10);
    pathEdit = new QLineEdit;
    pathEdit->setPlaceholderText("Program file path, for example D:/programs/test.txt");

    auto* startLabel = new QLabel("Start");
    startEdit = new QLineEdit("00");
    startEdit->setMaximumWidth(60);
    startEdit->setAlignment(Qt::AlignCenter);
    startEdit->setToolTip("Start address in hex (00 to FE)");

    auto* browse = new QPushButton("Browse");
    browse->setObjectName("browseBtn");
    auto* load = new QPushButton("Load");
    auto* run = new QPushButton("Run");
    run->setObjectName("runBtn");
    auto* reset = new QPushButton("Reset");
    reset->setObjectName("resetBtn");

    fileRow->addWidget(pathEdit, 1);
    fileRow->addWidget(startLabel);
    fileRow->addWidget(startEdit);
    fileRow->addWidget(browse);
    fileRow->addWidget(load);
    fileRow->addWidget(run);
    fileRow->addWidget(reset);
    root->addLayout(fileRow);

    // ----- registers and memory -----
    auto* tables = new QHBoxLayout;
    tables->setSpacing(16);

    regTable = new QTableWidget(16, 1);
    regTable->setHorizontalHeaderLabels({"Value"});
    for (int i = 0; i < 16; i++)
        regTable->setVerticalHeaderItem(i, new QTableWidgetItem("R" + QString::number(i, 16).toUpper()));
    regTable->setAlternatingRowColors(true);
    regTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    regTable->setSelectionMode(QAbstractItemView::NoSelection);
    regTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    regTable->verticalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    regTable->setMaximumWidth(170);

    memTable = new QTableWidget(16, 16);
    for (int i = 0; i < 16; i++) {
        QString h = QString::number(i, 16).toUpper();
        memTable->setHorizontalHeaderItem(i, new QTableWidgetItem(h));
        memTable->setVerticalHeaderItem(i, new QTableWidgetItem(h + "0"));
    }
    memTable->setAlternatingRowColors(true);
    memTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    memTable->setSelectionMode(QAbstractItemView::NoSelection);
    memTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    memTable->verticalHeader()->setSectionResizeMode(QHeaderView::Stretch);

    auto* regCol = new QVBoxLayout;
    regCol->addWidget(section("REGISTERS"));
    regCol->addWidget(regTable);
    auto* memCol = new QVBoxLayout;
    memCol->addWidget(section("MEMORY"));
    memCol->addWidget(memTable);
    tables->addLayout(regCol);
    tables->addLayout(memCol, 1);
    root->addLayout(tables, 4);

    // ----- screen output -----
    root->addWidget(section("SCREEN / MESSAGES"));
    output = new QPlainTextEdit;
    output->setReadOnly(true);
    root->addWidget(output, 1);

    setCentralWidget(central);
    setStyleSheet(STYLE);
    setWindowTitle("Vole Machine");
    resize(1000, 760);
    setMinimumSize(800, 600);

    redirect = new CoutRedirect(output);   // from now on cout shows in the box

    connect(browse, &QPushButton::clicked, this, &MainWindow::onBrowse);
    connect(load,   &QPushButton::clicked, this, &MainWindow::onLoad);
    connect(run,    &QPushButton::clicked, this, &MainWindow::onRun);
    connect(reset,  &QPushButton::clicked, this, &MainWindow::onReset);

    refresh(false);
}

MainWindow::~MainWindow()
{
    delete redirect;
}

void MainWindow::refresh(bool highlightChanges)
{
    // registers: changed ones get an amber background after a run
    for (int i = 0; i < 16; i++) {
        int v = machine.Get_Register().read(i);
        auto* it = new QTableWidgetItem(hex2(v));
        it->setTextAlignment(Qt::AlignCenter);
        if (highlightChanges && v != prevReg[i]) {
            it->setBackground(QColor("#FFD166"));
            it->setForeground(QColor("#1B2A41"));
            QFont f = it->font();
            f.setBold(true);
            it->setFont(f);
        }
        regTable->setItem(i, 0, it);
        prevReg[i] = v;
    }

    // memory: non-zero cells in bold blue, the cell at the PC in green
    int pc = machine.Get_PC();
    for (int i = 0; i < 256; i++) {
        int v = machine.Get_Memory().read(i);
        auto* it = new QTableWidgetItem(hex2(v));
        it->setTextAlignment(Qt::AlignCenter);
        if (v != 0) {
            it->setForeground(QColor("#0B4F9E"));
            QFont f = it->font();
            f.setBold(true);
            it->setFont(f);
        }
        if (i == pc)
            it->setBackground(QColor("#9BE7A8"));
        memTable->setItem(i / 16, i % 16, it);
    }

    pcLabel->setText("PC: " + hex2(pc));
}

void MainWindow::onBrowse()
{
    QString f = QFileDialog::getOpenFileName(this, "Choose program file", "",
                                             "Text files (*.txt);;All files (*)");
    if (!f.isEmpty()) pathEdit->setText(f);
}

void MainWindow::onLoad()
{
    bool ok = false;
    int start = startEdit->text().toInt(&ok, 16);   // read as hex
    if (!ok || start < 0 || start > 254) {
        std::cout << "Invalid start address (use 00 to FE)\n";
        return;
    }

    std::string path = pathEdit->text().toStdString();
    machine.Reset();
    if (machine.Load_Program(path, static_cast<uint8_t>(start)))
        std::cout << "Program loaded at " << startEdit->text().toStdString() << "\n";
    else
        std::cout << "Could not load the program\n";
    refresh(false);
}
void MainWindow::onRun()
{
    bool ok = false;
    int start = startEdit->text().toInt(&ok, 16);
    if (!ok || start < 0 || start > 254) {
        std::cout << "Invalid start address (use 00 to FE)\n";
        return;
    }
    machine.Set_PC(start);
    machine.Run();
    refresh(true);
}

void MainWindow::onReset()
{
    machine.Reset();
    output->clear();
    std::cout << "Machine reset.\n";
    refresh(false);
}