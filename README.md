# SYNTRIX OS
### A Mini Operating System Resource Management Simulator

SYNTRIX OS is a Mini Operating System Resource Management Simulator developed in C++ using Qt Widgets. It demonstrates fundamental operating system concepts through process management, CPU scheduling, memory allocation, and deadlock avoidance in an interactive desktop application.

The project simulates core OS resource-management operations and presents their results through a graphical dashboard with a Cyberpunk Neon interface.

## Features

### 1. Process Management
- Register processes with arrival time, burst time, priority, and memory requirements.
- Display registered process details.
- Start and execute processes.
- Suspend and resume processes.
- Terminate processes.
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
- Resource allocation safety analysis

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
- Process lifecycle operations
- Empty and invalid input handling
- Dashboard updates
- GUI navigation and stability

## Version Control Workflow

The project follows a feature-branch workflow:

`feature branches → dev → main`

The `dev` branch is used for integration and testing, while `main` contains stable project releases.

## Project Purpose

The objective of SYNTRIX OS is to demonstrate fundamental Operating Systems concepts through practical C++ implementations and an interactive graphical simulation of resource-management operations.

**Note:** SYNTRIX OS is an educational operating system simulator. It does not replace or directly manage the hardware resources of an actual operating system.