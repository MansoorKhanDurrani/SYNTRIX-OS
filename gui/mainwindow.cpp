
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

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    setWindowTitle("Smart Computer Lab Resource Manager");
    resize(1400, 850);

    QWidget *central = new QWidget(this);
    QHBoxLayout *mainLayout = new QHBoxLayout(central);
    mainLayout->setContentsMargins(0, 0, 0, 0);
    mainLayout->setSpacing(0);

    // SIDEBAR
    QWidget *sidebar = new QWidget();
    sidebar->setFixedWidth(245);
    sidebar->setStyleSheet("background-color: #0D131B;");

    QVBoxLayout *sideLayout = new QVBoxLayout(sidebar);
    sideLayout->setContentsMargins(20, 30, 20, 20);
    sideLayout->setSpacing(12);

    QLabel *logo = new QLabel("SMART LAB");
    logo->setStyleSheet(
        "color: #20B486;"
        "font-size: 23px;"
        "font-weight: bold;"
        "padding-bottom: 5px;"
    );

    QLabel *subtitle = new QLabel("RESOURCE MANAGER");
    subtitle->setStyleSheet(
        "color: #7D8B9B;"
        "font-size: 10px;"
        "letter-spacing: 2px;"
        "padding-bottom: 30px;"
    );

    sideLayout->addWidget(logo);
    sideLayout->addWidget(subtitle);

    // MAIN PAGE STACK
    pages = new QStackedWidget();

    setupDashboardPage();
    setupProcessesPage();
    setupCPUSchedulingPage();
    setupMemoryPage();
    setupDeadlockPage();

    // SIDEBAR NAVIGATION
    QStringList menuItems = {
        "Overview",
        "Processes",
        "CPU Scheduling",
        "Memory Management",
        "Deadlock Management"
    };

    for (int i = 0; i < menuItems.size(); i++) {

        QPushButton *button = new QPushButton(menuItems[i]);
        button->setCursor(Qt::PointingHandCursor);
        button->setMinimumHeight(45);

        button->setStyleSheet(
            "QPushButton {"
            "color: #AAB6C5;"
            "background: transparent;"
            "border: none;"
            "border-radius: 8px;"
            "text-align: left;"
            "padding-left: 15px;"
            "font-size: 13px;"
            "}"
            "QPushButton:hover {"
            "background-color: #182531;"
            "color: #20B486;"
            "}"
        );

        connect(button, &QPushButton::clicked,
        this, [this, i]() {

    pages->setCurrentIndex(i);

    if (i == 0) {
        refreshDashboard();
    }
});

        sideLayout->addWidget(button);
    }

    sideLayout->addStretch();

    QLabel *version = new QLabel("SMART LAB  |  v1.0");
    version->setStyleSheet(
        "color: #526172;"
        "font-size: 10px;"
        "padding: 10px;"
    );

    sideLayout->addWidget(version);

    // MAIN CONTENT
    QWidget *content = new QWidget();
    content->setStyleSheet("background-color: #080B10;");

    QVBoxLayout *contentLayout = new QVBoxLayout(content);
    contentLayout->setContentsMargins(0, 0, 0, 0);
    contentLayout->addWidget(pages);

    mainLayout->addWidget(sidebar);
    mainLayout->addWidget(content, 1);

    setCentralWidget(central);
    
    // Global dark theme styling
    
    // Global dark theme styling
    this->setStyleSheet(this->styleSheet() + R"(

        QLabel {
            color: #EAF2F8;
            font-size: 17px;
        }

        QLineEdit {
            background-color: #1B2634;
            color: #FFFFFF;
            border: 1px solid #34465A;
            border-radius: 6px;
            padding: 10px;
            font-size: 16px;
            selection-background-color: #176B87;
            selection-color: #FFFFFF;
        }

        QLineEdit:focus {
            border: 1px solid #20B486;
        }

        QLineEdit::placeholder {
            color: #91A0B3;
        }

        QPushButton {
            font-size: 16px;
        }

        QTableWidget {
            font-size: 16px;
        }

        QHeaderView::section {
            font-size: 16px;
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
    layout->setContentsMargins(35, 30, 35, 30);
    layout->setSpacing(18);

    QLabel *heading = new QLabel("Process Management");
    heading->setStyleSheet(
        "color: #F0F4F8;"
        "font-size: 27px;"
        "font-weight: bold;"
    );

    QLabel *description = new QLabel(
        "Register and manage computer lab processes."
    );
    description->setStyleSheet("color: #8493A5;");

    layout->addWidget(heading);
    layout->addWidget(description);

    // PROCESS INPUT PANEL
    QFrame *inputPanel = new QFrame();
    inputPanel->setStyleSheet(
        "QFrame {"
        "background-color: #111923;"
        "border: 1px solid #202C39;"
        "border-radius: 12px;"
        "}"
    );

    QVBoxLayout *panelLayout = new QVBoxLayout(inputPanel);
    panelLayout->setContentsMargins(22, 20, 22, 20);
    panelLayout->setSpacing(15);

    QLabel *formTitle = new QLabel("Register New Process");
    formTitle->setStyleSheet(
        "color: #F0F4F8;"
        "font-size: 17px;"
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
        input->setValidator(new QIntValidator(0, 100000, input));

        input->setStyleSheet(
            "QLineEdit {"
            "background-color: #080B10;"
            "color: #F0F4F8;"
            "border: 1px solid #293746;"
            "border-radius: 7px;"
            "padding: 10px;"
            "}"
            "QLineEdit:focus {"
            "border: 1px solid #20B486;"
            "}"
        );

        return input;
    };

    arrivalInput = createInput("Arrival Time");
    burstInput = createInput("Burst Time");
    priorityInput = createInput("Priority");
    memoryInput = createInput("Memory in MB");

    formLayout->addWidget(new QLabel("Arrival Time"), 0, 0);
    formLayout->addWidget(new QLabel("Burst Time"), 0, 1);
    formLayout->addWidget(new QLabel("Priority"), 0, 2);
    formLayout->addWidget(new QLabel("Memory (MB)"), 0, 3);

    formLayout->addWidget(arrivalInput, 1, 0);
    formLayout->addWidget(burstInput, 1, 1);
    formLayout->addWidget(priorityInput, 1, 2);
    formLayout->addWidget(memoryInput, 1, 3);

    for (int i = 0; i < 4; i++) {
        formLayout->setColumnStretch(i, 1);
    }

    panelLayout->addLayout(formLayout);

    QPushButton *addButton = new QPushButton("+  Add Process");
    addButton->setCursor(Qt::PointingHandCursor);
    addButton->setMinimumHeight(42);

    addButton->setStyleSheet(
        "QPushButton {"
        "background-color: #20B486;"
        "color: #080B10;"
        "font-weight: bold;"
        "border: none;"
        "border-radius: 7px;"
        "padding: 8px 18px;"
        "}"
        "QPushButton:hover {"
        "background-color: #28C99A;"
        "}"
    );

    panelLayout->addWidget(addButton);

    layout->addWidget(inputPanel);

    // PROCESS TABLE
    QLabel *tableTitle = new QLabel("Registered Processes");
    tableTitle->setStyleSheet(
        "color: #F0F4F8;"
        "font-size: 17px;"
        "font-weight: bold;"
    );

    layout->addWidget(tableTitle);

    processTable = new QTableWidget();
    processTable->setColumnCount(5);

    processTable->setHorizontalHeaderLabels({
        "Process ID",
        "Arrival Time",
        "Burst Time",
        "Priority",
        "Memory (MB)"
    });

    processTable->horizontalHeader()->setSectionResizeMode(
        QHeaderView::Stretch
    );

    processTable->verticalHeader()->setVisible(false);
    processTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    processTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    processTable->setAlternatingRowColors(true);

    processTable->setStyleSheet(
        "QTableWidget {"
        "background-color: #111923;"
        "color: #DCE5EE;"
        "gridline-color: #263342;"
        "border: 1px solid #202C39;"
        "border-radius: 8px;"
        "}"
        "QHeaderView::section {"
        "background-color: #182531;"
        "color: #20B486;"
        "padding: 12px;"
        "border: none;"
        "font-weight: bold;"
        "}"
        "QTableWidget::item {"
        "padding: 8px;"
        "}"
    );

    layout->addWidget(processTable, 1);

    connect(addButton, &QPushButton::clicked,
            this, &MainWindow::addProcess);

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

        processTable->setItem(
            i, 0,
            new QTableWidgetItem(
                QString::fromStdString(p.processID)
            )
        );

        processTable->setItem(
            i, 1,
            new QTableWidgetItem(QString::number(p.arrivalTime))
        );

        processTable->setItem(
            i, 2,
            new QTableWidgetItem(QString::number(p.burstTime))
        );

        processTable->setItem(
            i, 3,
            new QTableWidgetItem(QString::number(p.priority))
        );

        processTable->setItem(
            i, 4,
            new QTableWidgetItem(QString::number(p.memoryRequired))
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

    layout->setContentsMargins(35, 30, 35, 30);
    layout->setSpacing(20);

    QLabel *heading = new QLabel("CPU Scheduling");
    heading->setStyleSheet(
        "color: #F0F4F8;"
        "font-size: 27px;"
        "font-weight: bold;"
    );

    QLabel *description = new QLabel(
        "Execute FCFS and Round Robin scheduling algorithms."
    );
    description->setStyleSheet("color: #8493A5;");

    // Algorithm controls
    QFrame *controlPanel = new QFrame();
    controlPanel->setStyleSheet(
        "QFrame { background-color: #111923; border-radius: 12px; }"
    );

    QHBoxLayout *controlLayout = new QHBoxLayout(controlPanel);

    QPushButton *fcfsButton = new QPushButton("Run FCFS");
    QPushButton *rrButton = new QPushButton("Run Round Robin");

    fcfsButton->setStyleSheet(
        "QPushButton { background-color: #176B87; color: white;"
        "padding: 12px 22px; border-radius: 7px; font-weight: bold; }"
        "QPushButton:hover { background-color: #2185A5; }"
    );

    rrButton->setStyleSheet(
        "QPushButton { background-color: #7047A3; color: white;"
        "padding: 12px 22px; border-radius: 7px; font-weight: bold; }"
        "QPushButton:hover { background-color: #865CC0; }"
    );

    controlLayout->addWidget(fcfsButton);
    controlLayout->addWidget(rrButton);
    controlLayout->addStretch();

    // Results table
    cpuResultsTable = new QTableWidget(0, 4);
    cpuResultsTable->setHorizontalHeaderLabels({
        "Process ID", "Completion Time",
        "Turnaround Time", "Waiting Time"
    });

    cpuResultsTable->horizontalHeader()->setSectionResizeMode(
        QHeaderView::Stretch
    );

    cpuResultsTable->setStyleSheet(
        "QTableWidget { background-color: #111923; color: #F0F4F8;"
        "gridline-color: #263444; border: none; }"
        "QHeaderView::section { background-color: #192635;"
        "color: #20B486; padding: 10px; border: none; }"
    );

    layout->addWidget(heading);
    layout->addWidget(description);
    layout->addWidget(controlPanel);
    layout->addWidget(cpuResultsTable);
    layout->addStretch();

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

    layout->setContentsMargins(35, 30, 35, 30);
    layout->setSpacing(20);

    QLabel *heading = new QLabel("Memory Management");
    heading->setStyleSheet(
        "color: #F0F4F8;"
        "font-size: 27px;"
        "font-weight: bold;"
    );

    QLabel *description = new QLabel(
        "Allocate memory to registered processes using First Fit."
    );
    description->setStyleSheet("color: #8493A5;");

    // Memory block input panel
    QFrame *inputPanel = new QFrame();
    inputPanel->setStyleSheet(
        "QFrame { background-color: #111923; border-radius: 12px; }"
    );

    QVBoxLayout *inputLayout = new QVBoxLayout(inputPanel);

    QLabel *inputLabel = new QLabel(
        "Memory Block Sizes (MB)"
    );
    inputLabel->setStyleSheet(
        "color: #F0F4F8; font-weight: bold;"
    );

    memoryBlocksInput = new QLineEdit();
    memoryBlocksInput->setPlaceholderText(
        "Example: 100, 500, 200, 300"
    );
    memoryBlocksInput->setStyleSheet(
        "QLineEdit { background-color: #192635; color: white;"
        "padding: 12px; border: 1px solid #263444;"
        "border-radius: 6px; }"
    );

    QPushButton *allocateButton =
        new QPushButton("Run First Fit Allocation");

    allocateButton->setStyleSheet(
        "QPushButton { background-color: #176B87; color: white;"
        "padding: 12px 22px; border-radius: 7px;"
        "font-weight: bold; }"
        "QPushButton:hover { background-color: #2185A5; }"
    );

    inputLayout->addWidget(inputLabel);
    inputLayout->addWidget(memoryBlocksInput);
    inputLayout->addWidget(allocateButton);

    // Allocation results table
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

    memoryResultsTable->setStyleSheet(
        "QTableWidget { background-color: #111923; color: #F0F4F8;"
        "gridline-color: #263444; border: none; }"
        "QHeaderView::section { background-color: #192635;"
        "color: #20B486; padding: 10px; border: none; }"
    );

    layout->addWidget(heading);
    layout->addWidget(description);
    layout->addWidget(inputPanel);
    layout->addWidget(memoryResultsTable);
    layout->addStretch();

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

    QLabel *heading = new QLabel("Deadlock Management");
    QLabel *description = new QLabel(
        "Analyze system safety using Banker's Algorithm."
    );

    heading->setStyleSheet(
        "font-size: 26px; font-weight: bold; color: #EAF2F8;"
    );

    description->setStyleSheet(
        "font-size: 13px; color: #9AAABD;"
    );

    QLabel *allocationLabel = new QLabel(
        "Allocation Matrix (one process per row):"
    );

    allocationInput = new QLineEdit();
    allocationInput->setPlaceholderText(
        "Example: 0 1 0; 2 0 0; 3 0 2"
    );

    QLabel *maximumLabel = new QLabel(
        "Maximum Matrix (one process per row):"
    );

    maximumInput = new QLineEdit();
    maximumInput->setPlaceholderText(
        "Example: 7 5 3; 3 2 2; 9 0 2"
    );

    QLabel *availableLabel = new QLabel(
        "Available Resources:"
    );

    availableInput = new QLineEdit();
    availableInput->setPlaceholderText(
        "Example: 3 3 2"
    );

    QPushButton *runButton = new QPushButton(
        "Run Banker's Algorithm"
    );

    runButton->setStyleSheet(
        "QPushButton {"
        "background-color: #176B87;"
        "color: white;"
        "padding: 12px;"
        "border-radius: 6px;"
        "font-weight: bold;"
        "}"
        "QPushButton:hover {"
        "background-color: #2185A5;"
        "}"
    );

    layout->addWidget(heading);
    layout->addWidget(description);
    layout->addSpacing(20);

    layout->addWidget(allocationLabel);
    layout->addWidget(allocationInput);

    layout->addWidget(maximumLabel);
    layout->addWidget(maximumInput);

    layout->addWidget(availableLabel);
    layout->addWidget(availableInput);

    layout->addSpacing(15);
    layout->addWidget(runButton);

    layout->addStretch();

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

    QLabel *heading = new QLabel("Dashboard Overview");
    heading->setStyleSheet(
        "font-size: 26px;"
        "font-weight: bold;"
        "color: #EAF2F8;"
    );

    QLabel *description = new QLabel(
        "Monitor CPU scheduling, memory allocation, and deadlock status."
    );

    description->setStyleSheet(
        "font-size: 14px;"
        "color: #91A0B3;"
    );

    layout->addWidget(heading);
    layout->addWidget(description);

    // KPI Cards
    QGridLayout *kpiLayout = new QGridLayout();
    kpiLayout->setSpacing(15);

    auto createCard = [](QString title, QLabel **valueLabel) {

        QFrame *card = new QFrame();
        card->setStyleSheet(
            "QFrame {"
            "background-color: #111923;"
            "border: 1px solid #253447;"
            "border-radius: 12px;"
            "}"
        );

        QVBoxLayout *cardLayout = new QVBoxLayout(card);
        cardLayout->setContentsMargins(18, 18, 18, 18);

        QLabel *titleLabel = new QLabel(title);
        titleLabel->setStyleSheet(
            "color: #91A0B3;"
            "font-size: 13px;"
            "border: none;"
        );

        *valueLabel = new QLabel("Not Run");
        (*valueLabel)->setStyleSheet(
            "color: #20B486;"
            "font-size: 25px;"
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

    // CPU Information
   
// CPU Scheduling and Gantt Chart
QFrame *cpuCard = new QFrame();

cpuCard->setStyleSheet(
    "QFrame {"
    "background-color: #111923;"
    "border: 1px solid #253447;"
    "border-radius: 12px;"
    "}"
);

QVBoxLayout *cpuLayout = new QVBoxLayout(cpuCard);

QLabel *cpuTitle = new QLabel("CPU Scheduling Performance");
cpuTitle->setStyleSheet(
    "font-size: 19px;"
    "font-weight: bold;"
    "border: none;"
);

cpuAlgorithmValue = new QLabel("Not Run");
cpuAlgorithmValue->setStyleSheet(
    "color: #20B486;"
    "font-size: 16px;"
    "border: none;"
);
// CPU Performance Metrics
averageWaitingValue = new QLabel("Average Waiting Time: Not Run");

averageTurnaroundValue = new QLabel(
    "Average Turnaround Time: Not Run"
);

averageWaitingValue->setStyleSheet(
    "color: #AAB6C5;"
    "font-size: 14px;"
    "border: none;"
);

averageTurnaroundValue->setStyleSheet(
    "color: #AAB6C5;"
    "font-size: 14px;"
    "border: none;"
);

QLabel *ganttTitle = new QLabel("CPU Gantt Chart");
ganttTitle->setStyleSheet(
    "font-size: 15px;"
    "font-weight: bold;"
    "border: none;"
);

ganttChartContainer = new QWidget();

QVBoxLayout *ganttLayout = new QVBoxLayout(ganttChartContainer);
ganttLayout->setContentsMargins(0, 10, 0, 10);
ganttLayout->setSpacing(3);

cpuLayout->addWidget(cpuTitle);
cpuLayout->addWidget(cpuAlgorithmValue);
cpuLayout->addWidget(averageWaitingValue);
cpuLayout->addWidget(averageTurnaroundValue);
cpuLayout->addWidget(ganttTitle);
cpuLayout->addWidget(ganttChartContainer);

layout->addWidget(cpuCard);
// Memory Allocation Visualization
QFrame *memoryCard = new QFrame();

memoryCard->setStyleSheet(
    "QFrame {"
    "background-color: #111923;"
    "border: 1px solid #253447;"
    "border-radius: 12px;"
    "}"
);

QVBoxLayout *memoryLayout = new QVBoxLayout(memoryCard);

QLabel *memoryTitle = new QLabel("Memory Allocation Overview");

memoryTitle->setStyleSheet(
    "font-size: 19px;"
    "font-weight: bold;"
    "border: none;"
);

memoryChartContainer = new QWidget();

QVBoxLayout *memoryChartLayout =
    new QVBoxLayout(memoryChartContainer);

memoryChartLayout->setContentsMargins(0, 8, 0, 8);
memoryChartLayout->setSpacing(8);

memoryLayout->addWidget(memoryTitle);
memorySummaryValue = new QLabel(
    "Total: Not Run | Allocated: Not Run | Free: Not Run"
);

memorySummaryValue->setStyleSheet(
    "color: #91A0B3;"
    "font-size: 14px;"
    "border: none;"
);

memoryLayout->addWidget(memorySummaryValue);
memoryLayout->addWidget(memoryChartContainer);

layout->addWidget(memoryCard);


    // Deadlock Information
    QFrame *deadlockCard = new QFrame();
    deadlockCard->setStyleSheet(
        "background-color: #111923;"
        "border: 1px solid #253447;"
        "border-radius: 12px;"
    );

    QVBoxLayout *deadlockLayout = new QVBoxLayout(deadlockCard);

    QLabel *deadlockTitle = new QLabel("Deadlock Management");
    deadlockTitle->setStyleSheet(
        "font-size: 19px;"
        "font-weight: bold;"
        "border: none;"
    );

    safeSequenceValue = new QLabel("Not Run");
    safeSequenceValue->setWordWrap(true);
    safeSequenceValue->setStyleSheet(
        "color: #20B486;"
        "font-size: 15px;"
        "border: none;"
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

    currentMemoryResults =
        firstFitMemoryAllocation(processes, memoryBlocks);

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
        background-color: #176B87;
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
    ? "color: #20B486; font-size: 22px; font-weight: bold;"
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
    ? "color: #20B486; font-size: 15px; font-weight: bold;"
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

        QString blockColor = (entry.processID == "P1") ? "#176B87" :
                     (entry.processID == "P2") ? "#6D4BC3" :
                     (entry.processID == "P3") ? "#167D68" :
                     "#A65D36";

block->setStyleSheet(
    QString("background-color: %1;"
            "border: 1px solid #20B486;"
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
    "#176B87", "#6D4BC3", "#167D68", "#A65D36"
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
    "background-color: #20B486;"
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
    "#20B486",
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

