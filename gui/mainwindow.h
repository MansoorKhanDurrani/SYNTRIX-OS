
#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <vector>
#include "../include/common.h"
#include "../include/cpu_scheduling.h"
#include "../include/memory_management.h"
#include "../include/deadlock_management.h"
#include "../include/dashboard.h"

class QStackedWidget;
class QLineEdit;
class QTableWidget;
class QLabel;
class QWidget;
class QPushButton;
class MainWindow : public QMainWindow

{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);

private:
    QStackedWidget *pages;

    // Process Management
    std::vector<Process> processes;
    QLineEdit *arrivalInput;
    QLineEdit *burstInput;
    QLineEdit *priorityInput;
    QLineEdit *memoryInput;
    QTableWidget *processTable;
    DashboardData currentDashboardData;
    // Process Lifecycle Management
QPushButton *startProcessButton = nullptr;
QPushButton *executeProcessButton = nullptr;
QPushButton *suspendProcessButton = nullptr;
QPushButton *resumeProcessButton = nullptr;
QPushButton *terminateProcessButton = nullptr;

QLabel *lifecycleStatusLabel = nullptr;

void startSelectedProcess();
void executeSelectedProcess();
void suspendSelectedProcess();
void resumeSelectedProcess();
void terminateSelectedProcess();

void updateProcessControls();
QString getProcessStateText(ProcessState state) const;

    
    
    // CPU Scheduling
QTableWidget *cpuResultsTable;
CPUResults currentCPUResults;
// Dashboard
QLabel *totalProcessesValue;
QLabel *cpuUtilizationValue;
QLabel *averageWaitingValue;
QLabel *averageTurnaroundValue;
QLabel *memoryUsageValue;
QLabel *memorySummaryValue;
QLabel *deadlockStatusValue;


QLabel *cpuAlgorithmValue;
QLabel *safeSequenceValue;

QWidget *cpuChartContainer;
QWidget *memoryChartContainer;

// CPU Gantt Chart
QWidget *ganttChartContainer;
void displayGanttChart();


void refreshDashboard();
void displayMemoryChart();
// Memory Management
MemoryResults currentMemoryResults;

QLineEdit *memoryBlocksInput;
QTableWidget *memoryResultsTable;

// Deadlock Management
DeadlockResults currentDeadlockResults;

QLineEdit *allocationInput;
QLineEdit *maximumInput;
QLineEdit *availableInput;

void runBankersAlgorithm();

void runFirstFit();
void displayMemoryResults();

void runFCFS();
void runRoundRobin();
void displayCPUResults();

    void setupDashboardPage();
    void setupProcessesPage();
    void setupCPUSchedulingPage();
    void setupMemoryPage();
    void setupDeadlockPage();

    void addProcess();
    void refreshProcessTable();
};

#endif
