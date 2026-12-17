
#include "mainwindow.h"

#include <QLabel>
#include <QFrame>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QPushButton>
#include <QWidget>
#include <QStackedWidget>
#include <QLineEdit>
#include <QTableWidget>
#include <QHeaderView>
#include <QMessageBox>
#include <QIntValidator>
#include <QFormLayout>
#include <QGridLayout>
#include <QAbstractItemView>
#include "../include/cpu_scheduling.h"
#include <QComboBox>
#include <QInputDialog>
#include <QStringList>
#include <QRegularExpression>
#include <QScrollArea>


MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    setWindowTitle("SYNTRIX OS | System Resource Manager");
    resize(1400, 850);

    QWidget *central = new QWidget(this);
    central->setObjectName("centralBackground");

    QHBoxLayout *mainLayout = new QHBoxLayout(central);
    mainLayout->setContentsMargins(0, 0, 0, 0);
    mainLayout->setSpacing(0);

    // SIDEBAR
    QWidget *sidebar = new QWidget();
    sidebar->setObjectName("sidebar");
    sidebar->setFixedWidth(245);

    QVBoxLayout *sideLayout = new QVBoxLayout(sidebar);
    sideLayout->setContentsMargins(20, 30, 20, 20);
    sideLayout->setSpacing(12);

    QLabel *logo = new QLabel("SYNTRIX");
    logo->setObjectName("logo");

    QLabel *subtitle = new QLabel("OS RESOURCE CONTROL");
    subtitle->setObjectName("subtitle");

    sideLayout->addWidget(logo);
    sideLayout->addWidget(subtitle);

    // PAGE STACK
    pages = new QStackedWidget();

    setupDashboardPage();
    setupProcessesPage();
    setupCPUSchedulingPage();
    setupMemoryPage();
    setupDeadlockPage();

    // NAVIGATION
    QStringList menuItems = {
        "Overview",
        "Processes",
        "CPU Scheduling",
        "Memory Management",
        "Deadlock Management"
    };

    for (int i = 0; i < menuItems.size(); i++) {

        QPushButton *button = new QPushButton(menuItems[i]);
        button->setObjectName("navButton");
        button->setCursor(Qt::PointingHandCursor);
        button->setMinimumHeight(46);
        button->setCheckable(true);

        if (i == 0)
            button->setChecked(true);

        connect(button, &QPushButton::clicked,
                this, [this, i, button]() {

            pages->setCurrentIndex(i);

            if (i == 0)
                refreshDashboard();

            // Update active navigation button
            QWidget *parentWidget = button->parentWidget();

            for (QPushButton *nav :
                 parentWidget->findChildren<QPushButton*>()) {
                nav->setChecked(nav == button);
            }
        });

        sideLayout->addWidget(button);
    }

    sideLayout->addStretch();

    QLabel *version = new QLabel("SYNTRIX OS  |  v1.0");
    version->setObjectName("versionLabel");
    sideLayout->addWidget(version);

    // MAIN CONTENT
    QWidget *content = new QWidget();
    content->setObjectName("mainContent");

    QVBoxLayout *contentLayout = new QVBoxLayout(content);
    contentLayout->setContentsMargins(0, 0, 0, 0);

    QScrollArea *scrollArea = new QScrollArea();
    scrollArea->setWidgetResizable(true);
    scrollArea->setFrameShape(QFrame::NoFrame);
    scrollArea->setHorizontalScrollBarPolicy(Qt::ScrollBarAsNeeded);
    scrollArea->setVerticalScrollBarPolicy(Qt::ScrollBarAsNeeded);
    scrollArea->setWidget(pages);

    contentLayout->addWidget(scrollArea);

    mainLayout->addWidget(sidebar);
    mainLayout->addWidget(content, 1);

    setCentralWidget(central);

    // CYBERPUNK NEON GLASS THEME
    setStyleSheet(R"(

        QWidget#centralBackground {
            background-color: #090D1F;
        }

        QWidget#sidebar {
            background-color: #0D1226;
            border-right: 1px solid #253052;
        }

        QWidget#mainContent {
            background-color: #090D1F;
        }

        QLabel#logo {
            color: #00E5FF;
            font-size: 28px;
            font-weight: bold;
            letter-spacing: 3px;
            padding-bottom: 5px;
        }

        QLabel#subtitle {
            color: #A855F7;
            font-size: 10px;
            letter-spacing: 2px;
            padding-bottom: 30px;
        }

        QLabel#versionLabel {
            color: #687493;
            font-size: 10px;
            padding: 10px;
        }

        QPushButton#navButton {
            color: #AAB7D4;
            background-color: transparent;
            border: 1px solid transparent;
            border-radius: 9px;
            text-align: left;
            padding-left: 15px;
            font-size: 13px;
        }

        QPushButton#navButton:hover {
            color: #00E5FF;
            background-color: #171D38;
            border: 1px solid #35436D;
        }

        QPushButton#navButton:checked {
            color: #00E5FF;
            background-color: #172440;
            border: 1px solid #00AFCB;
            font-weight: bold;
        }

        QLabel {
            color: #EAFBFF;
            font-size: 14px;
            background: transparent;
        }

        QLineEdit {
            background-color: #171D38;
            color: #EAFBFF;
            border: 1px solid #35436D;
            border-radius: 8px;
            padding: 11px;
            font-size: 14px;
            selection-background-color: #00AFCB;
        }

        QLineEdit:focus {
            border: 1px solid #00E5FF;
        }

        QLineEdit::placeholder {
            color: #7886A7;
        }

        QPushButton {
            background-color: #172440;
            color: #EAFBFF;
            border: 1px solid #35436D;
            border-radius: 8px;
            padding: 10px 18px;
            font-weight: bold;
        }

        QPushButton:hover {
            background-color: #20345B;
            border: 1px solid #00E5FF;
            color: #00E5FF;
        }

        QPushButton:pressed {
            background-color: #263B65;
        }

        QPushButton:disabled {
            background-color: #101629;
            color: #596580;
            border: 1px solid #202A45;
        }

        QFrame {
            border-radius: 12px;
        }

        QTableWidget {
            background-color: #11182D;
            alternate-background-color: #171F38;
            color: #EAFBFF;
            gridline-color: #293555;
            border: 1px solid #35436D;
            border-radius: 10px;
            selection-background-color: #17445B;
            selection-color: #FFFFFF;
        }

        QHeaderView::section {
            background-color: #1B2542;
            color: #00E5FF;
            padding: 12px;
            border: none;
            border-bottom: 1px solid #35436D;
            font-weight: bold;
        }

        QTableWidget::item {
            padding: 8px;
        }

        QScrollArea {
            background-color: #090D1F;
            border: none;
        }

        QScrollBar:vertical {
            background-color: #0D1226;
            width: 10px;
            margin: 0;
        }

        QScrollBar::handle:vertical {
            background-color: #35436D;
            border-radius: 5px;
            min-height: 25px;
        }

        QScrollBar::handle:vertical:hover {
            background-color: #00AFCB;
        }

        QScrollBar::add-line:vertical,
        QScrollBar::sub-line:vertical {
            height: 0;
        }

        QComboBox {
            background-color: #171D38;
            color: #EAFBFF;
            border: 1px solid #35436D;
            border-radius: 8px;
            padding: 9px;
        }

        QComboBox QAbstractItemView {
            background-color: #171D38;
            color: #EAFBFF;
            selection-background-color: #20345B;
        }

        QMessageBox {
            background-color: #11182D;
        }

        QMessageBox QLabel {
            color: #EAFBFF;
        }

        QMessageBox QPushButton {
            min-width: 75px;
        }

    )");
}


// ==========================================
// PAGE 1: DASHBOARD
// ==========================================


void MainWindow::setupProcessesPage()
{
    QWidget *page = new QWidget();
    QVBoxLayout *layout = new QVBoxLayout(page);

    layout->setContentsMargins(30, 25, 30, 25);
    layout->setSpacing(18);

    const QString panelStyle =
        "QFrame {"
        "background-color: #171D38;"
        "border: 1px solid #35436D;"
        "border-radius: 14px;"
        "}";

    // PAGE HEADING
    QLabel *heading = new QLabel("Process Management");
    heading->setStyleSheet(
        "color: #EAFBFF;"
        "font-size: 27px;"
        "font-weight: bold;"
        "border: none;"
    );

    QLabel *description = new QLabel(
        "Register, monitor, and control system processes."
    );

    description->setStyleSheet(
        "color: #9BAAC8;"
        "font-size: 14px;"
        "border: none;"
    );

    layout->addWidget(heading);
    layout->addWidget(description);

    // PROCESS INPUT PANEL
    QFrame *inputPanel = new QFrame();
    inputPanel->setStyleSheet(panelStyle);

    QVBoxLayout *panelLayout = new QVBoxLayout(inputPanel);
    panelLayout->setContentsMargins(22, 20, 22, 20);
    panelLayout->setSpacing(15);

    QLabel *formTitle = new QLabel("Register New Process");
    formTitle->setStyleSheet(
        "color: #EAFBFF;"
        "font-size: 18px;"
        "font-weight: bold;"
        "border: none;"
    );

    panelLayout->addWidget(formTitle);

    QGridLayout *formLayout = new QGridLayout();
    formLayout->setHorizontalSpacing(15);
    formLayout->setVerticalSpacing(10);

    auto createInput = [](const QString &placeholder) {
        QLineEdit *input = new QLineEdit();

        input->setPlaceholderText(placeholder);
        input->setValidator(
            new QIntValidator(0, 100000, input)
        );

        input->setMinimumHeight(40);

        input->setStyleSheet(
            "QLineEdit {"
            "background-color: #0D1226;"
            "color: #EAFBFF;"
            "border: 1px solid #35436D;"
            "border-radius: 8px;"
            "padding: 9px;"
            "}"
            "QLineEdit:focus {"
            "border: 1px solid #00E5FF;"
            "background-color: #111A32;"
            "}"
        );

        return input;
    };

    arrivalInput = createInput("Arrival Time");
    burstInput = createInput("Burst Time");
    priorityInput = createInput("Priority");
    memoryInput = createInput("Memory in MB");

    QString labelStyle =
        "color: #B8C5DF;"
        "font-size: 13px;"
        "font-weight: bold;"
        "border: none;";

    QLabel *arrivalLabel = new QLabel("Arrival Time");
    QLabel *burstLabel = new QLabel("Burst Time");
    QLabel *priorityLabel = new QLabel("Priority");
    QLabel *memoryLabel = new QLabel("Memory (MB)");

    arrivalLabel->setStyleSheet(labelStyle);
    burstLabel->setStyleSheet(labelStyle);
    priorityLabel->setStyleSheet(labelStyle);
    memoryLabel->setStyleSheet(labelStyle);

    formLayout->addWidget(arrivalLabel, 0, 0);
    formLayout->addWidget(burstLabel, 0, 1);
    formLayout->addWidget(priorityLabel, 0, 2);
    formLayout->addWidget(memoryLabel, 0, 3);

    formLayout->addWidget(arrivalInput, 1, 0);
    formLayout->addWidget(burstInput, 1, 1);
    formLayout->addWidget(priorityInput, 1, 2);
    formLayout->addWidget(memoryInput, 1, 3);

    for (int i = 0; i < 4; i++) {
        formLayout->setColumnStretch(i, 1);
    }

    panelLayout->addLayout(formLayout);

    // ADD PROCESS BUTTON
    QPushButton *addButton = new QPushButton("+  Add Process");
    addButton->setCursor(Qt::PointingHandCursor);
    addButton->setMinimumHeight(43);

    addButton->setStyleSheet(
        "QPushButton {"
        "background-color: #00E5FF;"
        "color: #090D1F;"
        "font-weight: bold;"
        "border: none;"
        "border-radius: 8px;"
        "padding: 9px 18px;"
        "}"
        "QPushButton:hover {"
        "background-color: #7CF3FF;"
        "}"
        "QPushButton:pressed {"
        "background-color: #00B8D4;"
        "}"
    );

    panelLayout->addWidget(addButton);

    layout->addWidget(inputPanel);

    // REGISTERED PROCESSES TABLE
    QLabel *tableTitle = new QLabel("Registered Processes");

    tableTitle->setStyleSheet(
        "color: #EAFBFF;"
        "font-size: 18px;"
        "font-weight: bold;"
        "border: none;"
    );

    layout->addWidget(tableTitle);

    processTable = new QTableWidget(0, 7);

    processTable->setHorizontalHeaderLabels({
        "Process ID",
        "Arrival",
        "Burst",
        "Remaining",
        "Priority",
        "Memory (MB)",
        "Status"
    });

    processTable->horizontalHeader()->setSectionResizeMode(
        QHeaderView::Stretch
    );

    processTable->verticalHeader()->setVisible(false);
    processTable->setEditTriggers(
        QAbstractItemView::NoEditTriggers
    );
    processTable->setSelectionBehavior(
        QAbstractItemView::SelectRows
    );
    processTable->setAlternatingRowColors(true);
    processTable->setShowGrid(false);

    processTable->setStyleSheet(
        "QTableWidget {"
        "background-color: #0D1226;"
        "alternate-background-color: #141B35;"
        "color: #EAFBFF;"
        "gridline-color: #35436D;"
        "border: 1px solid #35436D;"
        "border-radius: 10px;"
        "selection-background-color: #35436D;"
        "selection-color: #00E5FF;"
        "}"
        "QHeaderView::section {"
        "background-color: #171D38;"
        "color: #00E5FF;"
        "padding: 12px;"
        "border: none;"
        "border-bottom: 2px solid #A855F7;"
        "font-weight: bold;"
        "}"
        "QTableWidget::item {"
        "padding: 9px;"
        "border: none;"
        "}"
        "QTableWidget::item:selected {"
        "background-color: #29345A;"
        "color: #00E5FF;"
        "}"
    );

    layout->addWidget(processTable, 1);

    // PROCESS LIFECYCLE CONTROL PANEL
    QFrame *controlPanel = new QFrame();
    controlPanel->setStyleSheet(panelStyle);

    QHBoxLayout *controlLayout = new QHBoxLayout(controlPanel);
    controlLayout->setContentsMargins(15, 12, 15, 12);
    controlLayout->setSpacing(10);

    startProcessButton = new QPushButton("Start");
    executeProcessButton = new QPushButton("Execute 1 Unit");
    suspendProcessButton = new QPushButton("Suspend");
    resumeProcessButton = new QPushButton("Resume");
    terminateProcessButton = new QPushButton("Terminate");

    QList<QPushButton*> lifecycleButtons = {
        startProcessButton,
        executeProcessButton,
        suspendProcessButton,
        resumeProcessButton,
        terminateProcessButton
    };

    for (QPushButton *button : lifecycleButtons) {
        button->setMinimumHeight(40);
        button->setCursor(Qt::PointingHandCursor);

        button->setStyleSheet(
            "QPushButton {"
            "background-color: #0D1226;"
            "color: #DCEBFF;"
            "border: 1px solid #35436D;"
            "border-radius: 8px;"
            "padding: 8px 14px;"
            "font-weight: bold;"
            "}"
            "QPushButton:hover {"
            "background-color: #29345A;"
            "border: 1px solid #A855F7;"
            "color: #EAFBFF;"
            "}"
            "QPushButton:pressed {"
            "background-color: #35436D;"
            "}"
            "QPushButton:disabled {"
            "color: #65718C;"
            "background-color: #11172D;"
            "border: 1px solid #252E4D;"
            "}"
        );

        controlLayout->addWidget(button);
    }

    lifecycleStatusLabel = new QLabel(
        "Select a process to manage its lifecycle."
    );

    lifecycleStatusLabel->setStyleSheet(
        "color: #9BAAC8;"
        "font-size: 13px;"
        "padding: 5px;"
        "border: none;"
    );

    layout->addWidget(controlPanel);
    layout->addWidget(lifecycleStatusLabel);

    // CONNECTIONS
    connect(addButton, &QPushButton::clicked,
            this, &MainWindow::addProcess);

    connect(startProcessButton, &QPushButton::clicked,
            this, &MainWindow::startSelectedProcess);

    connect(executeProcessButton, &QPushButton::clicked,
            this, &MainWindow::executeSelectedProcess);

    connect(suspendProcessButton, &QPushButton::clicked,
            this, &MainWindow::suspendSelectedProcess);

    connect(resumeProcessButton, &QPushButton::clicked,
            this, &MainWindow::resumeSelectedProcess);

    connect(terminateProcessButton, &QPushButton::clicked,
            this, &MainWindow::terminateSelectedProcess);

    connect(processTable, &QTableWidget::itemSelectionChanged,
            this, &MainWindow::updateProcessControls);

    pages->addWidget(page);
}


// ==========================================
// ADD PROCESS
// ==========================================

void MainWindow::addProcess()
{
    if (arrivalInput->text().isEmpty() ||
        burstInput->text().isEmpty() ||
        priorityInput->text().isEmpty() ||
        memoryInput->text().isEmpty()) {

        QMessageBox::warning(
            this,
            "Missing Information",
            "Please fill in all process details."
        );

        return;
    }

    int arrival = arrivalInput->text().toInt();
    int burst = burstInput->text().toInt();
    int priority = priorityInput->text().toInt();
    int memory = memoryInput->text().toInt();

    if (burst <= 0 || priority <= 0 || memory <= 0) {
        QMessageBox::warning(
            this,
            "Invalid Input",
            "Burst Time, Priority and Memory must be greater than zero."
        );

        return;
    }

    Process p;

    p.processID = "P" + QString::number(
        static_cast<int>(processes.size()) + 1
    ).toStdString();

    p.arrivalTime = arrival;
    p.burstTime = burst;
    p.remainingTime = p.burstTime;
    p.priority = priority;
    p.memoryRequired = memory;

    processes.push_back(p);

    refreshProcessTable();

    arrivalInput->clear();
    burstInput->clear();
    priorityInput->clear();
    memoryInput->clear();

    QMessageBox::information(
        this,
        "Success",
        "Process registered successfully."
    );
}

// ==========================================
// REFRESH PROCESS TABLE
// ==========================================

void MainWindow::refreshProcessTable()
{
    processTable->setRowCount(
        static_cast<int>(processes.size())
    );

    for (int i = 0; i < static_cast<int>(processes.size()); i++) {

        const Process &p = processes[i];

        // Process ID
        processTable->setItem(
            i, 0,
            new QTableWidgetItem(
                QString::fromStdString(p.processID)
            )
        );

        // Arrival Time
        processTable->setItem(
            i, 1,
            new QTableWidgetItem(QString::number(p.arrivalTime))
        );

        // Burst Time
        processTable->setItem(
            i, 2,
            new QTableWidgetItem(QString::number(p.burstTime))
        );

        // Remaining Time
        processTable->setItem(
            i, 3,
            new QTableWidgetItem(QString::number(p.remainingTime))
        );

        // Priority
        processTable->setItem(
            i, 4,
            new QTableWidgetItem(QString::number(p.priority))
        );

        // Memory
        processTable->setItem(
            i, 5,
            new QTableWidgetItem(QString::number(p.memoryRequired))
        );

        // Process Status
        processTable->setItem(
            i, 6,
            new QTableWidgetItem(getProcessStateText(p.state))
        );
    }
}

// ==========================================
// PAGE 3: CPU SCHEDULING
// ==========================================

void MainWindow::setupCPUSchedulingPage()
{
    QWidget *page = new QWidget();
    QVBoxLayout *layout = new QVBoxLayout(page);

    layout->setContentsMargins(30, 25, 30, 25);
    layout->setSpacing(20);

    const QString panelStyle =
        "QFrame {"
        "background-color: #171D38;"
        "border: 1px solid #35436D;"
        "border-radius: 14px;"
        "}";

    // PAGE HEADING
    QLabel *heading = new QLabel("CPU Scheduling");

    heading->setStyleSheet(
        "color: #EAFBFF;"
        "font-size: 27px;"
        "font-weight: bold;"
        "border: none;"
    );

    QLabel *description = new QLabel(
        "Execute FCFS and Round Robin scheduling algorithms."
    );

    description->setStyleSheet(
        "color: #9BAAC8;"
        "font-size: 14px;"
        "border: none;"
    );

    layout->addWidget(heading);
    layout->addWidget(description);

    // ALGORITHM CONTROL PANEL
    QFrame *controlPanel = new QFrame();
    controlPanel->setStyleSheet(panelStyle);

    QVBoxLayout *panelLayout = new QVBoxLayout(controlPanel);
    panelLayout->setContentsMargins(22, 20, 22, 20);
    panelLayout->setSpacing(15);

    QLabel *controlTitle = new QLabel("Select Scheduling Algorithm");

    controlTitle->setStyleSheet(
        "color: #EAFBFF;"
        "font-size: 18px;"
        "font-weight: bold;"
        "border: none;"
    );

    panelLayout->addWidget(controlTitle);

    QHBoxLayout *controlLayout = new QHBoxLayout();
    controlLayout->setSpacing(15);

    QPushButton *fcfsButton = new QPushButton("Run FCFS");
    QPushButton *rrButton = new QPushButton("Run Round Robin");

    fcfsButton->setMinimumHeight(45);
    rrButton->setMinimumHeight(45);

    fcfsButton->setCursor(Qt::PointingHandCursor);
    rrButton->setCursor(Qt::PointingHandCursor);

    fcfsButton->setStyleSheet(
        "QPushButton {"
        "background-color: #00E5FF;"
        "color: #090D1F;"
        "padding: 11px 24px;"
        "border: none;"
        "border-radius: 8px;"
        "font-weight: bold;"
        "font-size: 14px;"
        "}"
        "QPushButton:hover {"
        "background-color: #7CF3FF;"
        "}"
        "QPushButton:pressed {"
        "background-color: #00B8D4;"
        "}"
    );

    rrButton->setStyleSheet(
        "QPushButton {"
        "background-color: #A855F7;"
        "color: white;"
        "padding: 11px 24px;"
        "border: none;"
        "border-radius: 8px;"
        "font-weight: bold;"
        "font-size: 14px;"
        "}"
        "QPushButton:hover {"
        "background-color: #BE83FA;"
        "}"
        "QPushButton:pressed {"
        "background-color: #8738D0;"
        "}"
    );

    controlLayout->addWidget(fcfsButton);
    controlLayout->addWidget(rrButton);
    controlLayout->addStretch();

    panelLayout->addLayout(controlLayout);

    layout->addWidget(controlPanel);

    // RESULTS SECTION
    QLabel *resultsTitle = new QLabel("Scheduling Results");

    resultsTitle->setStyleSheet(
        "color: #EAFBFF;"
        "font-size: 19px;"
        "font-weight: bold;"
        "border: none;"
    );

    layout->addWidget(resultsTitle);

    // RESULTS TABLE
    cpuResultsTable = new QTableWidget(0, 4);

    cpuResultsTable->setHorizontalHeaderLabels({
        "Process ID",
        "Completion Time",
        "Turnaround Time",
        "Waiting Time"
    });

    cpuResultsTable->horizontalHeader()->setSectionResizeMode(
        QHeaderView::Stretch
    );

    cpuResultsTable->verticalHeader()->setVisible(false);

    cpuResultsTable->setEditTriggers(
        QAbstractItemView::NoEditTriggers
    );

    cpuResultsTable->setSelectionBehavior(
        QAbstractItemView::SelectRows
    );

    cpuResultsTable->setAlternatingRowColors(true);
    cpuResultsTable->setShowGrid(false);

    cpuResultsTable->setStyleSheet(
        "QTableWidget {"
        "background-color: #0D1226;"
        "alternate-background-color: #141B35;"
        "color: #EAFBFF;"
        "gridline-color: #35436D;"
        "border: 1px solid #35436D;"
        "border-radius: 10px;"
        "selection-background-color: #29345A;"
        "selection-color: #00E5FF;"
        "}"
        "QHeaderView::section {"
        "background-color: #171D38;"
        "color: #00E5FF;"
        "padding: 13px;"
        "border: none;"
        "border-bottom: 2px solid #A855F7;"
        "font-weight: bold;"
        "}"
        "QTableWidget::item {"
        "padding: 10px;"
        "border: none;"
        "}"
    );

    layout->addWidget(cpuResultsTable, 1);

    // BUTTON CONNECTIONS
    connect(fcfsButton, &QPushButton::clicked,
            this, &MainWindow::runFCFS);

    connect(rrButton, &QPushButton::clicked,
            this, &MainWindow::runRoundRobin);

    pages->addWidget(page);
}



// ==========================================
// PAGE 4: MEMORY MANAGEMENT
// ==========================================


void MainWindow::setupMemoryPage()
{
    QWidget *page = new QWidget();
    QVBoxLayout *layout = new QVBoxLayout(page);

    layout->setContentsMargins(30, 25, 30, 25);
    layout->setSpacing(20);

    const QString panelStyle =
        "QFrame {"
        "background-color: #171D38;"
        "border: 1px solid #35436D;"
        "border-radius: 14px;"
        "}";

    // PAGE HEADING
    QLabel *heading = new QLabel("Memory Management");

    heading->setStyleSheet(
        "color: #EAFBFF;"
        "font-size: 27px;"
        "font-weight: bold;"
        "border: none;"
    );

    QLabel *description = new QLabel(
        "Allocate memory to registered processes using First Fit."
    );

    description->setStyleSheet(
        "color: #9BAAC8;"
        "font-size: 14px;"
        "border: none;"
    );

    layout->addWidget(heading);
    layout->addWidget(description);

    // MEMORY INPUT PANEL
    QFrame *inputPanel = new QFrame();
    inputPanel->setStyleSheet(panelStyle);

    QVBoxLayout *inputLayout = new QVBoxLayout(inputPanel);

    inputLayout->setContentsMargins(22, 20, 22, 20);
    inputLayout->setSpacing(15);

    QLabel *inputTitle = new QLabel("Memory Allocation Configuration");

    inputTitle->setStyleSheet(
        "color: #EAFBFF;"
        "font-size: 18px;"
        "font-weight: bold;"
        "border: none;"
    );

    QLabel *inputLabel = new QLabel(
        "Memory Block Sizes (MB)"
    );

    inputLabel->setStyleSheet(
        "color: #B8C5DF;"
        "font-size: 13px;"
        "font-weight: bold;"
        "border: none;"
    );

    memoryBlocksInput = new QLineEdit();

    memoryBlocksInput->setPlaceholderText(
        "Example: 100, 500, 200, 300"
    );

    memoryBlocksInput->setMinimumHeight(43);

    memoryBlocksInput->setStyleSheet(
        "QLineEdit {"
        "background-color: #0D1226;"
        "color: #EAFBFF;"
        "padding: 10px;"
        "border: 1px solid #35436D;"
        "border-radius: 8px;"
        "}"
        "QLineEdit:focus {"
        "border: 1px solid #00E5FF;"
        "background-color: #111A32;"
        "}"
    );

    QPushButton *allocateButton =
        new QPushButton("Run First Fit Allocation");

    allocateButton->setMinimumHeight(45);
    allocateButton->setCursor(Qt::PointingHandCursor);

    allocateButton->setStyleSheet(
        "QPushButton {"
        "background-color: #A855F7;"
        "color: white;"
        "padding: 11px 22px;"
        "border: none;"
        "border-radius: 8px;"
        "font-weight: bold;"
        "font-size: 14px;"
        "}"
        "QPushButton:hover {"
        "background-color: #BE83FA;"
        "}"
        "QPushButton:pressed {"
        "background-color: #8738D0;"
        "}"
    );

    inputLayout->addWidget(inputTitle);
    inputLayout->addWidget(inputLabel);
    inputLayout->addWidget(memoryBlocksInput);
    inputLayout->addWidget(allocateButton);

    layout->addWidget(inputPanel);

    // ALLOCATION RESULTS SECTION
    QLabel *resultsTitle = new QLabel("Memory Allocation Results");

    resultsTitle->setStyleSheet(
        "color: #EAFBFF;"
        "font-size: 19px;"
        "font-weight: bold;"
        "border: none;"
    );

    layout->addWidget(resultsTitle);

    // RESULTS TABLE
    memoryResultsTable = new QTableWidget(0, 5);

    memoryResultsTable->setHorizontalHeaderLabels({
        "Process ID",
        "Required Memory",
        "Allocated Block",
        "Remaining Memory",
        "Status"
    });

    memoryResultsTable->horizontalHeader()->setSectionResizeMode(
        QHeaderView::Stretch
    );

    memoryResultsTable->verticalHeader()->setVisible(false);

    memoryResultsTable->setEditTriggers(
        QAbstractItemView::NoEditTriggers
    );

    memoryResultsTable->setSelectionBehavior(
        QAbstractItemView::SelectRows
    );

    memoryResultsTable->setAlternatingRowColors(true);
    memoryResultsTable->setShowGrid(false);

    memoryResultsTable->setStyleSheet(
        "QTableWidget {"
        "background-color: #0D1226;"
        "alternate-background-color: #141B35;"
        "color: #EAFBFF;"
        "gridline-color: #35436D;"
        "border: 1px solid #35436D;"
        "border-radius: 10px;"
        "selection-background-color: #29345A;"
        "selection-color: #00E5FF;"
        "}"
        "QHeaderView::section {"
        "background-color: #171D38;"
        "color: #00E5FF;"
        "padding: 13px;"
        "border: none;"
        "border-bottom: 2px solid #A855F7;"
        "font-weight: bold;"
        "}"
        "QTableWidget::item {"
        "padding: 10px;"
        "border: none;"
        "}"
        "QTableWidget::item:selected {"
        "background-color: #29345A;"
        "color: #00E5FF;"
        "}"
    );

    layout->addWidget(memoryResultsTable, 1);

    layout->addStretch();

    // BUTTON CONNECTION
    connect(allocateButton, &QPushButton::clicked,
            this, &MainWindow::runFirstFit);

    pages->addWidget(page);
}


// ==========================================
// PAGE 5: DEADLOCK MANAGEMENT
// ==========================================


void MainWindow::setupDeadlockPage()
{
    QWidget *page = new QWidget();
    QVBoxLayout *layout = new QVBoxLayout(page);

    layout->setContentsMargins(30, 25, 30, 25);
    layout->setSpacing(18);

    const QString panelStyle =
        "QFrame {"
        "background-color: #171D38;"
        "border: 1px solid #35436D;"
        "border-radius: 14px;"
        "}";

    // PAGE HEADING
    QLabel *heading = new QLabel("Deadlock Management");

    heading->setStyleSheet(
        "font-size: 27px;"
        "font-weight: bold;"
        "color: #EAFBFF;"
        "border: none;"
    );

    QLabel *description = new QLabel(
        "Analyze system safety using Banker's Algorithm."
    );

    description->setStyleSheet(
        "font-size: 14px;"
        "color: #9BAAC8;"
        "border: none;"
    );

    layout->addWidget(heading);
    layout->addWidget(description);

    // RESOURCE INPUT PANEL
    QFrame *inputPanel = new QFrame();
    inputPanel->setStyleSheet(panelStyle);

    QVBoxLayout *inputLayout = new QVBoxLayout(inputPanel);
    inputLayout->setContentsMargins(22, 20, 22, 20);
    inputLayout->setSpacing(16);

    QLabel *inputTitle = new QLabel(
        "Resource Allocation Configuration"
    );

    inputTitle->setStyleSheet(
        "font-size: 18px;"
        "font-weight: bold;"
        "color: #EAFBFF;"
        "border: none;"
    );

    inputLayout->addWidget(inputTitle);

    // COMMON INPUT STYLE
    auto createResourceInput = [](const QString &placeholder) {

        QLineEdit *input = new QLineEdit();

        input->setPlaceholderText(placeholder);
        input->setMinimumHeight(43);

        input->setStyleSheet(
            "QLineEdit {"
            "background-color: #0D1226;"
            "color: #EAFBFF;"
            "padding: 10px;"
            "border: 1px solid #35436D;"
            "border-radius: 8px;"
            "}"
            "QLineEdit:focus {"
            "border: 1px solid #00E5FF;"
            "background-color: #111A32;"
            "}"
        );

        return input;
    };

    QString labelStyle =
        "color: #B8C5DF;"
        "font-size: 13px;"
        "font-weight: bold;"
        "border: none;";

    // ALLOCATION MATRIX
    QLabel *allocationLabel = new QLabel(
        "Allocation Matrix (one process per row)"
    );

    allocationLabel->setStyleSheet(labelStyle);

    allocationInput = createResourceInput(
        "Example: 0 1 0; 2 0 0; 3 0 2"
    );

    inputLayout->addWidget(allocationLabel);
    inputLayout->addWidget(allocationInput);

    // MAXIMUM MATRIX
    QLabel *maximumLabel = new QLabel(
        "Maximum Matrix (one process per row)"
    );

    maximumLabel->setStyleSheet(labelStyle);

    maximumInput = createResourceInput(
        "Example: 7 5 3; 3 2 2; 9 0 2"
    );

    inputLayout->addWidget(maximumLabel);
    inputLayout->addWidget(maximumInput);

    // AVAILABLE RESOURCES
    QLabel *availableLabel = new QLabel(
        "Available Resources"
    );

    availableLabel->setStyleSheet(labelStyle);

    availableInput = createResourceInput(
        "Example: 3 3 2"
    );

    inputLayout->addWidget(availableLabel);
    inputLayout->addWidget(availableInput);

    layout->addWidget(inputPanel);

    // BANKER'S ALGORITHM BUTTON
    QPushButton *runButton = new QPushButton(
        "Run Banker's Algorithm"
    );

    runButton->setMinimumHeight(46);
    runButton->setCursor(Qt::PointingHandCursor);

    runButton->setStyleSheet(
        "QPushButton {"
        "background-color: #A855F7;"
        "color: white;"
        "padding: 12px 22px;"
        "border: none;"
        "border-radius: 8px;"
        "font-weight: bold;"
        "font-size: 14px;"
        "}"
        "QPushButton:hover {"
        "background-color: #BE83FA;"
        "}"
        "QPushButton:pressed {"
        "background-color: #8738D0;"
        "}"
    );

    layout->addWidget(runButton);

    layout->addStretch();

    // BUTTON CONNECTION
    connect(
        runButton,
        &QPushButton::clicked,
        this,
        &MainWindow::runBankersAlgorithm
    );

    pages->addWidget(page);
}



void MainWindow::setupDashboardPage()
{
    QWidget *page = new QWidget();
    QVBoxLayout *layout = new QVBoxLayout(page);

    layout->setContentsMargins(30, 25, 30, 25);
    layout->setSpacing(20);

    // Dashboard Heading
    QLabel *heading = new QLabel("Dashboard Overview");
    heading->setStyleSheet(
        "font-size: 27px;"
        "font-weight: bold;"
        "color: #EAFBFF;"
        "border: none;"
    );

    QLabel *description = new QLabel(
        "Monitor CPU scheduling, memory allocation, and deadlock status."
    );

    description->setStyleSheet(
        "font-size: 14px;"
        "color: #9BAAC8;"
        "border: none;"
    );

    layout->addWidget(heading);
    layout->addWidget(description);

    // Reusable Glass Card Style
    const QString cardStyle =
        "QFrame {"
        "background-color: #171D38;"
        "border: 1px solid #35436D;"
        "border-radius: 14px;"
        "}";

    // KPI Cards
    QGridLayout *kpiLayout = new QGridLayout();
    kpiLayout->setSpacing(16);

    auto createCard = [](QString title, QLabel **valueLabel) {

        QFrame *card = new QFrame();

        card->setStyleSheet(
            "QFrame {"
            "background-color: #171D38;"
            "border: 1px solid #35436D;"
            "border-radius: 14px;"
            "}"
        );

        QVBoxLayout *cardLayout = new QVBoxLayout(card);
        cardLayout->setContentsMargins(20, 18, 20, 18);
        cardLayout->setSpacing(12);

        QLabel *titleLabel = new QLabel(title);
        titleLabel->setStyleSheet(
            "color: #9BAAC8;"
            "font-size: 12px;"
            "font-weight: bold;"
            "letter-spacing: 1px;"
            "border: none;"
        );

        *valueLabel = new QLabel("Not Run");
        (*valueLabel)->setStyleSheet(
            "color: #00E5FF;"
            "font-size: 26px;"
            "font-weight: bold;"
            "border: none;"
        );

        cardLayout->addWidget(titleLabel);
        cardLayout->addWidget(*valueLabel);

        return card;
    };

    kpiLayout->addWidget(
        createCard("TOTAL PROCESSES", &totalProcessesValue), 0, 0
    );

    kpiLayout->addWidget(
        createCard("CPU UTILIZATION", &cpuUtilizationValue), 0, 1
    );

    kpiLayout->addWidget(
        createCard("MEMORY USAGE", &memoryUsageValue), 1, 0
    );

    kpiLayout->addWidget(
        createCard("DEADLOCK STATUS", &deadlockStatusValue), 1, 1
    );

    layout->addLayout(kpiLayout);

    // CPU Scheduling Card
    QFrame *cpuCard = new QFrame();
    cpuCard->setStyleSheet(cardStyle);

    QVBoxLayout *cpuLayout = new QVBoxLayout(cpuCard);
    cpuLayout->setContentsMargins(22, 20, 22, 20);
    cpuLayout->setSpacing(12);

    QLabel *cpuTitle = new QLabel("CPU Scheduling Performance");
    cpuTitle->setStyleSheet(
        "font-size: 19px;"
        "font-weight: bold;"
        "color: #EAFBFF;"
        "border: none;"
    );

    cpuAlgorithmValue = new QLabel("Not Run");
    cpuAlgorithmValue->setStyleSheet(
        "color: #00E5FF;"
        "font-size: 16px;"
        "font-weight: bold;"
        "border: none;"
    );

    averageWaitingValue = new QLabel(
        "Average Waiting Time: Not Run"
    );

    averageTurnaroundValue = new QLabel(
        "Average Turnaround Time: Not Run"
    );

    averageWaitingValue->setStyleSheet(
        "color: #B8C5DF;"
        "font-size: 14px;"
        "border: none;"
    );

    averageTurnaroundValue->setStyleSheet(
        "color: #B8C5DF;"
        "font-size: 14px;"
        "border: none;"
    );

    QLabel *ganttTitle = new QLabel("CPU Gantt Chart");
    ganttTitle->setStyleSheet(
        "font-size: 15px;"
        "font-weight: bold;"
        "color: #A855F7;"
        "border: none;"
    );

    ganttChartContainer = new QWidget();
    ganttChartContainer->setStyleSheet(
        "background-color: #0D1226;"
        "border: 1px solid #35436D;"
        "border-radius: 10px;"
    );

    QVBoxLayout *ganttLayout = new QVBoxLayout(ganttChartContainer);
    ganttLayout->setContentsMargins(10, 10, 10, 10);
    ganttLayout->setSpacing(5);

    cpuLayout->addWidget(cpuTitle);
    cpuLayout->addWidget(cpuAlgorithmValue);
    cpuLayout->addWidget(averageWaitingValue);
    cpuLayout->addWidget(averageTurnaroundValue);
    cpuLayout->addWidget(ganttTitle);
    cpuLayout->addWidget(ganttChartContainer);

    layout->addWidget(cpuCard);

    // Memory Allocation Card
    QFrame *memoryCard = new QFrame();
    memoryCard->setStyleSheet(cardStyle);

    QVBoxLayout *memoryLayout = new QVBoxLayout(memoryCard);
    memoryLayout->setContentsMargins(22, 20, 22, 20);
    memoryLayout->setSpacing(12);

    QLabel *memoryTitle = new QLabel(
        "Memory Allocation Overview"
    );

    memoryTitle->setStyleSheet(
        "font-size: 19px;"
        "font-weight: bold;"
        "color: #EAFBFF;"
        "border: none;"
    );

    memorySummaryValue = new QLabel(
        "Total: Not Run | Allocated: Not Run | Free: Not Run"
    );

    memorySummaryValue->setStyleSheet(
        "color: #B8C5DF;"
        "font-size: 14px;"
        "border: none;"
    );

    memoryChartContainer = new QWidget();
    memoryChartContainer->setStyleSheet(
        "background-color: #0D1226;"
        "border: 1px solid #35436D;"
        "border-radius: 10px;"
    );

    QVBoxLayout *memoryChartLayout =
        new QVBoxLayout(memoryChartContainer);

    memoryChartLayout->setContentsMargins(10, 10, 10, 10);
    memoryChartLayout->setSpacing(8);

    memoryLayout->addWidget(memoryTitle);
    memoryLayout->addWidget(memorySummaryValue);
    memoryLayout->addWidget(memoryChartContainer);

    layout->addWidget(memoryCard);

    // Deadlock Management Card
    QFrame *deadlockCard = new QFrame();
    deadlockCard->setStyleSheet(cardStyle);

    QVBoxLayout *deadlockLayout = new QVBoxLayout(deadlockCard);
    deadlockLayout->setContentsMargins(22, 20, 22, 20);
    deadlockLayout->setSpacing(12);

    QLabel *deadlockTitle = new QLabel("Deadlock Management");

    deadlockTitle->setStyleSheet(
        "font-size: 19px;"
        "font-weight: bold;"
        "color: #EAFBFF;"
        "border: none;"
    );

    safeSequenceValue = new QLabel("Not Run");
    safeSequenceValue->setWordWrap(true);

    safeSequenceValue->setStyleSheet(
        "color: #00E5FF;"
        "font-size: 15px;"
        "font-weight: bold;"
        "background-color: #0D1226;"
        "border: 1px solid #35436D;"
        "border-radius: 8px;"
        "padding: 12px;"
    );

    deadlockLayout->addWidget(deadlockTitle);
    deadlockLayout->addWidget(safeSequenceValue);

    layout->addWidget(deadlockCard);

    layout->addStretch();

    pages->addWidget(page);
}



void MainWindow::runFCFS()
{
    if (processes.empty()) {
        QMessageBox::warning(
            this,
            "No Processes",
            "Please register processes before running FCFS."
        );
        return;
    }

    currentCPUResults = firstComeFirstServe(processes);

    displayCPUResults();
    refreshDashboard();
}


void MainWindow::displayCPUResults()
{
    cpuResultsTable->setRowCount(0);

    for (const Process& process : processes) {

        int completionTime = 0;

        // Find the final execution time of this process
        for (const GanttEntry& entry : currentCPUResults.ganttChart) {

            if (entry.processID == process.processID) {
                completionTime = entry.endTime;
            }
        }

        int turnaroundTime =
            completionTime - process.arrivalTime;

        int waitingTime =
            turnaroundTime - process.burstTime;

        int row = cpuResultsTable->rowCount();
        cpuResultsTable->insertRow(row);

        cpuResultsTable->setItem(
            row, 0,
            new QTableWidgetItem(
                QString::fromStdString(process.processID)
            )
        );

        cpuResultsTable->setItem(
            row, 1,
            new QTableWidgetItem(QString::number(completionTime))
        );

        cpuResultsTable->setItem(
            row, 2,
            new QTableWidgetItem(QString::number(turnaroundTime))
        );

        cpuResultsTable->setItem(
            row, 3,
            new QTableWidgetItem(QString::number(waitingTime))
        );
    }

    QMessageBox::information(
        this,
        "FCFS Completed",
        QString(
            "FCFS Scheduling Completed!\n\n"
            "Average Waiting Time: %1\n"
            "Average Turnaround Time: %2\n"
            "CPU Utilization: %3%"
        )
        .arg(currentCPUResults.averageWaitingTime, 0, 'f', 2)
        .arg(currentCPUResults.averageTurnaroundTime, 0, 'f', 2)
        .arg(currentCPUResults.cpuUtilization, 0, 'f', 2)
    );
}

void MainWindow::runRoundRobin()
{
    if (processes.empty()) {
        QMessageBox::warning(
            this,
            "No Processes",
            "Please register processes before running Round Robin."
        );
        return;
    }

    bool ok;

    int timeQuantum = QInputDialog::getInt(
        this,
        "Round Robin Scheduling",
        "Enter Time Quantum:",
        2,
        1,
        100000,
        1,
        &ok
    );

    if (!ok) {
        return;
    }

    currentCPUResults = roundRobin(processes, timeQuantum);

    displayCPUResults();
    refreshDashboard();
}


void MainWindow::runFirstFit()
{
    if (processes.empty()) {
        QMessageBox::warning(
            this,
            "No Processes",
            "Please register processes before allocating memory."
        );
        return;
    }

    QString input = memoryBlocksInput->text().trimmed();

    if (input.isEmpty()) {
        QMessageBox::warning(
            this,
            "Missing Input",
            "Please enter memory block sizes."
        );
        return;
    }

    QStringList blockValues = input.split(
        ",",
        Qt::SkipEmptyParts
    );

    std::vector<int> memoryBlocks;

    for (const QString& value : blockValues) {

        bool ok;
        int blockSize = value.trimmed().toInt(&ok);

        if (!ok || blockSize <= 0) {
            QMessageBox::warning(
                this,
                "Invalid Input",
                "Enter positive integer block sizes separated by commas."
            );
            return;
        }

        memoryBlocks.push_back(blockSize);
    }

    // Include only processes that are not terminated.
    std::vector<Process> activeProcesses;

    for (const Process& process : processes) {
        if (process.state != ProcessState::Terminated) {
            activeProcesses.push_back(process);
        }
    }

    // Handle the case where all processes are terminated.
    if (activeProcesses.empty()) {

        currentMemoryResults = MemoryResults();

        for (int block : memoryBlocks) {
            currentMemoryResults.totalMemory += block;
            currentMemoryResults.freeMemory += block;
        }

        currentMemoryResults.remainingBlocks = memoryBlocks;
        currentMemoryResults.evaluated = true;

    } else {

        currentMemoryResults =
            firstFitMemoryAllocation(activeProcesses, memoryBlocks);
    }

    if (!currentMemoryResults.evaluated) {
        QMessageBox::warning(
            this,
            "Allocation Failed",
            "Memory allocation could not be completed."
        );
        return;
    }

    displayMemoryResults();
    refreshDashboard();
}


void MainWindow::displayMemoryResults()
{
    memoryResultsTable->setRowCount(0);

    for (const MemoryAllocationEntry& entry :
         currentMemoryResults.allocationDetails) {

        int row = memoryResultsTable->rowCount();
        memoryResultsTable->insertRow(row);

        memoryResultsTable->setItem(
            row, 0,
            new QTableWidgetItem(
                QString::fromStdString(entry.processID)
            )
        );

        memoryResultsTable->setItem(
            row, 1,
            new QTableWidgetItem(
                QString("%1 MB").arg(entry.requiredMemory)
            )
        );

        QString blockText = entry.allocated
            ? QString("B%1").arg(entry.allocatedBlock)
            : "Not Allocated";

        QString remainingText = entry.allocated
            ? QString("%1 MB").arg(entry.remainingMemory)
            : "-";

        memoryResultsTable->setItem(
            row, 2, new QTableWidgetItem(blockText)
        );

        memoryResultsTable->setItem(
            row, 3, new QTableWidgetItem(remainingText)
        );

        memoryResultsTable->setItem(
            row, 4,
            new QTableWidgetItem(
                entry.allocated ? "Allocated" : "Failed"
            )
        );
    }

    QMessageBox::information(
        this,
        "First Fit Completed",
        QString(
            "First Fit Allocation Completed!\n\n"
            "Total Memory: %1 MB\n"
            "Allocated Memory: %2 MB\n"
            "Free Memory: %3 MB\n\n"
            "Allocated Processes: %4\n"
            "Unallocated Processes: %5"
        )
        .arg(currentMemoryResults.totalMemory)
        .arg(currentMemoryResults.allocatedMemory)
        .arg(currentMemoryResults.freeMemory)
        .arg(currentMemoryResults.allocatedProcesses)
        .arg(currentMemoryResults.unallocatedProcesses)
    );
}

void MainWindow::runBankersAlgorithm()
{
    // Read input fields
    QString allocationText = allocationInput->text().trimmed();
    QString maximumText = maximumInput->text().trimmed();
    QString availableText = availableInput->text().trimmed();

    if (allocationText.isEmpty() ||
        maximumText.isEmpty() ||
        availableText.isEmpty()) {

        QMessageBox::warning(
            this,
            "Missing Input",
            "Please enter all three resource inputs."
        );

        return;
    }

    // Convert matrix text into vectors
    auto parseMatrix = [](const QString& text,
                          vector<vector<int>>& matrix) -> bool {

        QStringList rows = text.split(
            ";", Qt::SkipEmptyParts
        );

        for (const QString& row : rows) {

            QStringList values = row.split(
                QRegularExpression("\\s+"),
                Qt::SkipEmptyParts
            );

            vector<int> rowValues;

            for (const QString& value : values) {

                bool valid;
                int number = value.toInt(&valid);

                if (!valid || number < 0) {
                    return false;
                }

                rowValues.push_back(number);
            }

            if (rowValues.empty()) {
                return false;
            }

            matrix.push_back(rowValues);
        }

        return !matrix.empty();
    };

    // Parse Allocation and Maximum matrices
    vector<vector<int>> allocation;
    vector<vector<int>> maximum;
    vector<int> available;

    if (!parseMatrix(allocationText, allocation) ||
        !parseMatrix(maximumText, maximum)) {

        QMessageBox::warning(
            this,
            "Invalid Input",
            "Enter valid non-negative integers in both matrices."
        );

        return;
    }

    // Parse Available resources
    QStringList availableValues = availableText.split(
        QRegularExpression("\\s+"),
        Qt::SkipEmptyParts
    );

    for (const QString& value : availableValues) {

        bool valid;
        int number = value.toInt(&valid);

        if (!valid || number < 0) {

            QMessageBox::warning(
                this,
                "Invalid Input",
                "Available resources must contain non-negative integers."
            );

            return;
        }

        available.push_back(number);
    }

    // Run Banker's Algorithm
    currentDeadlockResults = bankersAlgorithm(
        allocation,
        maximum,
        available
    );

    if (!currentDeadlockResults.evaluated) {

        QMessageBox::warning(
            this,
            "Invalid Matrix",
            "Check that both matrices have matching dimensions "
            "and Maximum values are not smaller than Allocation values."
        );

        return;
    }

    // Display result
    QString resultMessage;

    if (currentDeadlockResults.isSafe) {

        resultMessage = "SYSTEM STATUS: SAFE\n\nSafe Sequence:\n";

        for (size_t i = 0;
             i < currentDeadlockResults.safeSequence.size();
             i++) {

            resultMessage += "P" + QString::number(
                currentDeadlockResults.safeSequence[i]
            );

            if (i + 1 <
                currentDeadlockResults.safeSequence.size()) {
                resultMessage += " -> ";
            }
        }
    }
    else {

        resultMessage =
            "SYSTEM STATUS: UNSAFE\n\n"
            "No safe sequence exists.";
    }

    QMessageBox resultBox(this);

resultBox.setWindowTitle("Banker's Algorithm Results");
resultBox.setText(resultMessage);

resultBox.setStyleSheet(R"(
    QMessageBox {
        background-color: #111923;
    }

    QMessageBox QLabel {
        color: #EAF2F8;
        font-size: 16px;
        min-width: 350px;
    }

    QMessageBox QPushButton {
        background-color: #A855F7;
        color: white;
        border: none;
        border-radius: 6px;
        padding: 8px 20px;
        min-width: 70px;
    }
)");

resultBox.exec();
refreshDashboard();
}

void MainWindow::refreshDashboard()
{
    currentDashboardData = buildDashboardData(
        static_cast<int>(processes.size()),
        currentCPUResults,
        currentMemoryResults,
        currentDeadlockResults
    );

    // Total Processes
    totalProcessesValue->setText(
        QString::number(currentDashboardData.totalProcesses)
    );

    // CPU Scheduling
    if (currentDashboardData.cpu.evaluated) {

        cpuUtilizationValue->setText(
            QString::number(
                currentDashboardData.cpu.cpuUtilization, 'f', 2
            ) + "%"
        );

        cpuAlgorithmValue->setText(
            QString::fromStdString(
                currentDashboardData.cpu.algorithmName
            )
        );

        averageWaitingValue->setText(
            "Average Waiting Time: " +
            QString::number(
                currentDashboardData.cpu.averageWaitingTime, 'f', 2
            ) + " ms"
        );

        averageTurnaroundValue->setText(
            "Average Turnaround Time: " +
            QString::number(
                currentDashboardData.cpu.averageTurnaroundTime, 'f', 2
            ) + " ms"
        );
    }
    else {
        cpuUtilizationValue->setText("Not Run");
        cpuAlgorithmValue->setText("Not Run");
        averageWaitingValue->setText("Average Waiting Time: Not Run");
        averageTurnaroundValue->setText("Average Turnaround Time: Not Run");
    }

    // Memory Management
    if (currentDashboardData.memory.evaluated) {
        memoryUsageValue->setText(
            QString::number(
                currentDashboardData.memory.allocatedMemory
            ) + " / " +
            QString::number(
                currentDashboardData.memory.totalMemory
            ) + " MB"
        );
        double memoryUtilization =
    currentDashboardData.memory.totalMemory > 0
    ? (static_cast<double>(
        currentDashboardData.memory.allocatedMemory
    ) / currentDashboardData.memory.totalMemory) * 100.0
    : 0.0;

memorySummaryValue->setText(
    "Total: " +
    QString::number(currentDashboardData.memory.totalMemory) +
    " MB | Allocated: " +
    QString::number(currentDashboardData.memory.allocatedMemory) +
    " MB | Free: " +
    QString::number(currentDashboardData.memory.freeMemory) +
    " MB | Usage: " +
    QString::number(memoryUtilization, 'f', 2) + "%"
);
    }
    else {
    memoryUsageValue->setText("Not Run");
    memorySummaryValue->setText("Memory statistics: Not Run");
}

    // Deadlock Management
    if (currentDashboardData.deadlock.evaluated) {

        deadlockStatusValue->setText(
            currentDashboardData.deadlock.isSafe ? "SAFE" : "UNSAFE"
        );
        deadlockStatusValue->setStyleSheet(
    currentDashboardData.deadlock.isSafe
    ? "color: #00E5FF; font-size: 22px; font-weight: bold;"
    : "color: #F07878; font-size: 22px; font-weight: bold;"
);

        QString sequence;

        for (size_t i = 0;
             i < currentDashboardData.deadlock.safeSequence.size();
             i++) {

            if (!sequence.isEmpty()) {
                sequence += " -> ";
            }

            sequence += "P" + QString::number(
                currentDashboardData.deadlock.safeSequence[i]
            );
        }

        safeSequenceValue->setText(
            sequence.isEmpty() ? "No safe sequence" : sequence
        );
        safeSequenceValue->setStyleSheet(
    currentDashboardData.deadlock.isSafe
    ? "color: #00E5FF; font-size: 15px; font-weight: bold;"
    : "color: #F07878; font-size: 15px; font-weight: bold;"
);
    }
    else {
        deadlockStatusValue->setText("Not Run");
        deadlockStatusValue->setStyleSheet(
    "color: #91A0B3; font-size: 22px; font-weight: bold;"
);
        safeSequenceValue->setText("Not Run");
        safeSequenceValue->setStyleSheet(
    "color: #91A0B3; font-size: 15px; font-weight: bold;"
);
    }

    displayGanttChart();
    displayMemoryChart();
}



void MainWindow::displayGanttChart()


{
    QVBoxLayout *mainLayout =
        qobject_cast<QVBoxLayout*>(ganttChartContainer->layout());

    if (!mainLayout) {
        return;
    }

    // Clear previous chart
    // Clear previous chart safely
auto clearLayout = [](QLayout *layout, auto &&clearLayoutRef) -> void {

    while (QLayoutItem *item = layout->takeAt(0)) {

        if (item->widget()) {
            item->widget()->deleteLater();
        }
        else if (item->layout()) {
            clearLayoutRef(item->layout(), clearLayoutRef);
        }

        delete item;
    }
};

clearLayout(mainLayout, clearLayout);

    // Check whether CPU scheduling has been executed
    if (!currentCPUResults.evaluated ||
        currentCPUResults.ganttChart.empty()) {

        QLabel *message = new QLabel(
            "Run FCFS or Round Robin to view the Gantt Chart."
        );

        message->setStyleSheet("color: #91A0B3;");
        mainLayout->addWidget(message);
        return;
    }

    // Separate rows for process blocks and timeline
    QHBoxLayout *blocksLayout = new QHBoxLayout();
    QHBoxLayout *timeLayout = new QHBoxLayout();

    blocksLayout->setSpacing(3);
    timeLayout->setSpacing(3);

    for (const GanttEntry& entry : currentCPUResults.ganttChart) {

        int duration = entry.endTime - entry.startTime;

        // Process block
        QFrame *block = new QFrame();
        block->setMinimumHeight(65);

        QString blockColor = (entry.processID == "P1") ? "#A855F7" :
                     (entry.processID == "P2") ? "#6D4BC3" :
                     (entry.processID == "P3") ? "#167D68" :
                     "#A65D36";

block->setStyleSheet(
    QString("background-color: %1;"
            "border: 1px solid #00E5FF;"
            "border-radius: 6px;")
        .arg(blockColor)
);

        QVBoxLayout *blockLayout = new QVBoxLayout(block);

        QLabel *processLabel = new QLabel(
            QString::fromStdString(entry.processID)
        );

        processLabel->setAlignment(Qt::AlignCenter);
        processLabel->setStyleSheet(
            "color: white;"
            "font-size: 14px;"
            "font-weight: bold;"
            "border: none;"
        );

        QLabel *timeLabel = new QLabel(
            QString("%1 - %2")
                .arg(entry.startTime)
                .arg(entry.endTime)
        );

        timeLabel->setAlignment(Qt::AlignCenter);
        timeLabel->setStyleSheet(
            "color: #EAF2F8;"
            "font-size: 11px;"
            "border: none;"
        );

        blockLayout->addWidget(processLabel);
        blockLayout->addWidget(timeLabel);

        blocksLayout->addWidget(block, duration);

        // Timeline marker under each block
        QLabel *marker = new QLabel(
            QString("%1 - %2")
                .arg(entry.startTime)
                .arg(entry.endTime)
        );

        marker->setAlignment(Qt::AlignCenter);
        marker->setStyleSheet(
            "color: #91A0B3;"
            "font-size: 11px;"
            "border: none;"
        );

        timeLayout->addWidget(marker, duration);
    }

    mainLayout->addLayout(blocksLayout);
    mainLayout->addLayout(timeLayout);
    // Process color legend
QHBoxLayout *legendLayout = new QHBoxLayout();
legendLayout->setSpacing(15);

QStringList processNames = {"P1", "P2", "P3", "P4"};
QStringList processColors = {
    "#A855F7", "#6D4BC3", "#167D68", "#A65D36"
};

for (int i = 0; i < processNames.size(); i++) {

    QHBoxLayout *itemLayout = new QHBoxLayout();

    QFrame *colorBox = new QFrame();
    colorBox->setFixedSize(14, 14);
    colorBox->setStyleSheet(
        QString("background-color: %1; border-radius: 3px;")
            .arg(processColors[i])
    );

    QLabel *nameLabel = new QLabel(processNames[i]);
    nameLabel->setStyleSheet(
        "color: #EAF2F8; font-size: 12px; border: none;"
    );

    itemLayout->addWidget(colorBox);
    itemLayout->addWidget(nameLabel);

    QWidget *legendWidget = new QWidget();
legendWidget->setLayout(legendLayout);
legendWidget->setMinimumHeight(35);

mainLayout->addWidget(legendWidget);
}

legendLayout->addStretch();
mainLayout->addLayout(legendLayout);
}
void MainWindow::displayMemoryChart()
{
    QVBoxLayout *mainLayout =
        qobject_cast<QVBoxLayout*>(memoryChartContainer->layout());

    if (!mainLayout) {
        return;
    }

    // Clear previous visualization
    while (QLayoutItem *item = mainLayout->takeAt(0)) {

        if (item->widget()) {
            item->widget()->deleteLater();
        }

        delete item;
    }

    // Check whether memory allocation has been executed
    if (!currentMemoryResults.evaluated) {

        QLabel *message = new QLabel(
            "Run First Fit to view memory allocation."
        );

        message->setStyleSheet("color: #91A0B3; border: none;");
        mainLayout->addWidget(message);

        return;
    }

    // Display memory blocks
    for (size_t i = 0;
         i < currentMemoryResults.remainingBlocks.size();
         i++) {

        int remaining =
            currentMemoryResults.remainingBlocks[i];

        int total = remaining;

        for (const MemoryAllocationEntry& entry :
             currentMemoryResults.allocationDetails) {

            if (entry.allocated &&
                entry.allocatedBlock == static_cast<int>(i + 1)) {

                total += entry.requiredMemory;
            }
        }

        QLabel *blockLabel = new QLabel(
            QString("Block %1: %2 MB remaining / %3 MB total")
                .arg(i + 1)
                .arg(remaining)
                .arg(total)
        );

        blockLabel->setStyleSheet(
            "color: #EAF2F8;"
            "font-size: 14px;"
            "border: none;"
        );

        mainLayout->addWidget(blockLabel);

        // Calculate allocated memory
int allocated = total - remaining;

// Memory visualization bar
QWidget *bar = new QWidget();
bar->setFixedHeight(22);

QHBoxLayout *barLayout = new QHBoxLayout(bar);

barLayout->setContentsMargins(0, 0, 0, 0);
barLayout->setSpacing(2);

// Allocated memory segment
QFrame *allocatedSegment = new QFrame();

allocatedSegment->setStyleSheet(
    "background-color: #00E5FF;"
    "border-radius: 5px;"
);

// Free memory segment
QFrame *freeSegment = new QFrame();

freeSegment->setStyleSheet(
    "background-color: #8B5CF6;"
    "border-radius: 5px;"
);

// Display segments proportionally
barLayout->addWidget(allocatedSegment, allocated);
barLayout->addWidget(freeSegment, remaining);

mainLayout->addWidget(bar);
    }
    // Memory color legend
QHBoxLayout *legendLayout = new QHBoxLayout();
legendLayout->setSpacing(20);

QStringList memoryNames = {
    "Allocated Memory",
    "Free Memory"
};

QStringList memoryColors = {
    "#00E5FF",
    "#8B5CF6"
};

for (int i = 0; i < memoryNames.size(); i++) {

    QHBoxLayout *itemLayout = new QHBoxLayout();

    QFrame *colorBox = new QFrame();
    colorBox->setFixedSize(14, 14);

    colorBox->setStyleSheet(
        QString("background-color: %1; border-radius: 3px;")
            .arg(memoryColors[i])
    );

    QLabel *nameLabel = new QLabel(memoryNames[i]);
    nameLabel->setStyleSheet(
        "color: #EAF2F8; font-size: 12px; border: none;"
    );

    itemLayout->addWidget(colorBox);
    itemLayout->addWidget(nameLabel);

    legendLayout->addLayout(itemLayout);
}

legendLayout->addStretch();

QWidget *legendWidget = new QWidget();
legendWidget->setLayout(legendLayout);
legendWidget->setMinimumHeight(35);

mainLayout->addWidget(legendWidget);
}
QString MainWindow::getProcessStateText(ProcessState state) const
{
    switch (state) {

        case ProcessState::New:
            return "NEW";

        case ProcessState::Ready:
            return "READY";

        case ProcessState::Running:
            return "RUNNING";

        case ProcessState::Waiting:
            return "WAITING";

        case ProcessState::Terminated:
            return "TERMINATED";
    }

    return "UNKNOWN";
}
void MainWindow::updateProcessControls()
{
    int row = processTable->currentRow();

    // Disable all controls if no process is selected
    if (row < 0 || row >= static_cast<int>(processes.size())) {
        startProcessButton->setEnabled(false);
        executeProcessButton->setEnabled(false);
        suspendProcessButton->setEnabled(false);
        resumeProcessButton->setEnabled(false);
        terminateProcessButton->setEnabled(false);
        return;
    }

    const Process &p = processes[row];

    // Check whether another process is using the CPU
    bool cpuBusy = false;

    for (const Process &process : processes) {
        if (process.state == ProcessState::Running) {
            cpuBusy = true;
            break;
        }
    }

    startProcessButton->setEnabled(
        p.state == ProcessState::New
    );

    executeProcessButton->setEnabled(
        p.state == ProcessState::Running ||
        (p.state == ProcessState::Ready && !cpuBusy)
    );

    suspendProcessButton->setEnabled(
        p.state == ProcessState::Ready ||
        p.state == ProcessState::Running
    );

    resumeProcessButton->setEnabled(
        p.state == ProcessState::Waiting
    );

    terminateProcessButton->setEnabled(
        p.state != ProcessState::Terminated
    );
}
void MainWindow::startSelectedProcess()
{
    int row = processTable->currentRow();

    if (row < 0 || row >= static_cast<int>(processes.size()))
        return;

    Process &p = processes[row];

    if (p.state != ProcessState::New)
        return;

    p.state = ProcessState::Ready;

    lifecycleStatusLabel->setText(
        QString::fromStdString(p.processID) +
        " moved to READY state."
    );

    refreshProcessTable();
    processTable->selectRow(row);
    updateProcessControls();
}
void MainWindow::executeSelectedProcess()
{
    int row = processTable->currentRow();

    if (row < 0 || row >= static_cast<int>(processes.size()))
        return;

    Process &p = processes[row];

    // Start execution if process is READY
    if (p.state == ProcessState::Ready) {

        // Check whether CPU is occupied
        for (const Process &process : processes) {
            if (process.state == ProcessState::Running) {
                lifecycleStatusLabel->setText(
                    "CPU is busy with another process."
                );
                return;
            }
        }

        p.state = ProcessState::Running;
    }

    if (p.state != ProcessState::Running)
        return;

    // Execute one simulated CPU time unit
    if (p.remainingTime > 0) {
        p.remainingTime--;
    }

    if (p.remainingTime == 0) {
        p.state = ProcessState::Terminated;

        lifecycleStatusLabel->setText(
            QString::fromStdString(p.processID) +
            " completed execution and TERMINATED."
        );
    }
    else {
        lifecycleStatusLabel->setText(
            QString::fromStdString(p.processID) +
            " is RUNNING. Remaining time: " +
            QString::number(p.remainingTime)
        );
    }

    refreshProcessTable();
    processTable->selectRow(row);
    updateProcessControls();
}
void MainWindow::suspendSelectedProcess()
{
    int row = processTable->currentRow();

    if (row < 0 || row >= static_cast<int>(processes.size()))
        return;

    Process &p = processes[row];

    if (p.state != ProcessState::Ready &&
        p.state != ProcessState::Running)
        return;

    p.state = ProcessState::Waiting;
    p.suspended = true;

    lifecycleStatusLabel->setText(
        QString::fromStdString(p.processID) +
        " has been suspended and moved to WAITING."
    );

    refreshProcessTable();
    processTable->selectRow(row);
    updateProcessControls();
}
void MainWindow::resumeSelectedProcess()
{
    int row = processTable->currentRow();

    if (row < 0 || row >= static_cast<int>(processes.size()))
        return;

    Process &p = processes[row];

    if (p.state != ProcessState::Waiting)
        return;

    p.state = ProcessState::Ready;
    p.suspended = false;

    lifecycleStatusLabel->setText(
        QString::fromStdString(p.processID) +
        " resumed and moved to READY."
    );

    refreshProcessTable();
    processTable->selectRow(row);
    updateProcessControls();
}
void MainWindow::terminateSelectedProcess()
{
    int row = processTable->currentRow();

    if (row < 0 || row >= static_cast<int>(processes.size()))
        return;

    Process &p = processes[row];

    if (p.state == ProcessState::Terminated)
        return;

    p.state = ProcessState::Terminated;
    p.suspended = false;
    p.remainingTime = 0;

    lifecycleStatusLabel->setText(
        QString::fromStdString(p.processID) +
        " has been TERMINATED."
    );

    refreshProcessTable();
    processTable->selectRow(row);
    updateProcessControls();
}