
# SYNTRIX OS
### Smart Integrated System for Process Management, Resource Allocation and Operating System Simulation

A modular Mini Operating System Simulator developed in C++ with Qt Widgets. SYNTRIX OS demonstrates core operating system concepts through process management, CPU scheduling, memory allocation, and deadlock avoidance.


## Features

### 1. Process Management
- Register processes with arrival time, burst time, priority, and memory requirements.
- Display registered process details.
- Validate process inputs.

### 2. CPU Scheduling
Implemented algorithms:
- First Come First Serve (FCFS)
- Round Robin (RR)

Results include:
- Completion time
- Turnaround time
- Waiting time
- Average waiting time
- Average turnaround time
- CPU utilization
- Gantt chart visualization

### 3. Memory Management
Implemented algorithm:
- First Fit Memory Allocation

Results include:
- Process memory allocation
- Allocated and remaining memory blocks
- Total memory
- Allocated memory
- Free memory
- Memory utilization

### 4. Deadlock Avoidance
Implemented algorithm:
- Banker's Algorithm

Results include:
- Safe and unsafe state detection
- Safe sequence calculation

### 5. Results Dashboard
The Qt desktop dashboard provides:
- Total registered processes
- CPU utilization
- Memory utilization
- CPU Gantt chart with process color legend
- Memory allocation visualization with color legend
- Deadlock status and safe sequence

## Technologies Used
- C++
- Qt Widgets
- MinGW-w64 GCC
- Qt qmake
- Git and GitHub

## Project Structure

```text
Smart-Lab-Resource-Manager/
├── include/
├── src/
├── gui/
├── data/
├── tests/
├── .vscode/
├── main.cpp
├── SmartLabGUI.pro
└── README.md
```

## Build and Run

### Prerequisites
- C++ compiler (MinGW-w64 GCC)
- Qt 5 Widgets
- Qt qmake
- Git

### Configure Environment (Windows PowerShell)

```powershell
$env:PATH = "D:\DevTools\msys64\ucrt64\bin;D:\DevTools\msys64\usr\bin;$env:PATH"
$env:TEMP = "D:\DevTools\Temp"
$env:TMP = "D:\DevTools\Temp"
```

### Build the GUI

From the project root:

```powershell
qmake-qt5 SmartLabGUI.pro
mingw32-make
```

### Run the GUI

```powershell
.\release\SmartLabGUI.exe
```

## Testing

The project has been tested for:
- FCFS scheduling
- Round Robin scheduling
- First Fit memory allocation
- Banker's Algorithm safe and unsafe states
- Empty and invalid input handling
- Dashboard updates
- GUI navigation and stability

## Version Control Workflow

The project follows a feature-branch workflow:

`feature branches → dev → main`

## Project Purpose

The objective is to demonstrate fundamental Operating Systems concepts through practical C++ implementations and a graphical simulation of computer lab resource management.