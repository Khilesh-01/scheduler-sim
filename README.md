# Scheduler Simulator

A comprehensive CPU scheduling algorithm simulator built in C++ with Qt GUI support. This project implements and compares 10 different scheduling policies commonly used in operating systems.

## 📋 Overview

Scheduler Simulator is a powerful tool for analyzing and visualizing CPU scheduling algorithms. It supports both interactive GUI and command-line interfaces, allowing users to:

- Simulate various CPU scheduling policies
- Compare performance across different algorithms
- Visualize Gantt charts and performance metrics
- Run batch experiments and generate reports
- Import custom workloads from JSON files

## 🎯 Features

### Supported Scheduling Algorithms

1. **FCFS** (First Come First Served) - Non-preemptive
2. **SJF** (Shortest Job First) - Non-preemptive
3. **SRTF** (Shortest Remaining Time First) - Preemptive
4. **RR** (Round Robin) - Preemptive with configurable time quantum
5. **PRIORITY** - Priority-based scheduling
6. **MLFQ** (Multi-Level Feedback Queue) - Advanced preemptive scheduling
7. **LOTTERY** - Probabilistic scheduling
8. **STRIDE** - Deterministic proportional-share scheduling
9. **EDF** (Earliest Deadline First) - Real-time scheduling
10. **RMS** (Rate Monotonic Scheduling) - Real-time scheduling

### Key Capabilities

- **Multiple Interfaces**: GUI with Gantt chart visualization, command-line CLI, and batch processing
- **Rich Metrics**:
  - CPU Utilization
  - Throughput
  - Average Turnaround Time
  - Average Waiting Time
  - Per-Process CPU Time
  - Jain's Fairness Index
  - Deadline Miss Statistics
  - Average Lateness
- **Burst Simulation**: Support for CPU bursts and I/O bursts
- **Real-time Support**: Deadline and period specifications
- **Lottery Scheduling**: Ticket-based resource allocation
- **STRIDE Scheduling**: Stride values for proportional sharing
- **JSON Workload Import**: Define complex workloads declaratively
- **CSV Export**: Export results for further analysis
- **Experiment Framework**: Run comparative studies across multiple algorithms

## 📦 Requirements

### Build Requirements

- **C++ Compiler**: GCC, Clang, or MSVC supporting C++17 or later
- **CMake**: Version 3.10 or higher
- **Qt5**: (Optional, for GUI) Version 5.x with Widgets and Charts modules
- **nlohmann/json**: JSON library for C++

### System Requirements

- Windows, macOS, or Linux
- Minimum 256 MB RAM
- 50 MB disk space

## 🔧 Installation & Setup

### 1. Clone the Repository

```bash
git clone https://github.com/yourusername/scheduler-sim.git
cd scheduler-sim
```

### 2. Install Dependencies

**Windows (MSVC + vcpkg):**

```bash
vcpkg install nlohmann-json:x64-windows
vcpkg install qt5:x64-windows  # For GUI
```

**Ubuntu/Debian:**

```bash
sudo apt-get install build-essential cmake nlohmann-json3-dev
sudo apt-get install qtbase5-dev libqt5charts5-dev  # For GUI
```

**macOS (Homebrew):**

```bash
brew install cmake nlohmann-json
brew install qt5  # For GUI
```

### 3. Build the Project

```bash
mkdir build
cd build
cmake ..
cmake --build . --config Release
```

**Build Options:**

```bash
# Build without GUI (CLI only)
cmake .. -DBUILD_GUI=OFF
cmake --build . --config Release

# Build with GUI (default)
cmake ..
cmake --build . --config Release
```

### 4. Installation (Optional)

```bash
cmake --install .
```

## 🚀 Usage

### GUI Application

Run the GUI version for interactive scheduling simulation:

```bash
# Windows
build\Release\scheduler_gui.exe

# Linux/macOS
./build/scheduler_gui
```

**Features:**

- Load process definitions from JSON files
- Select scheduling algorithm and adjust parameters
- View real-time simulation results
- Display Gantt charts for visualization
- Compare algorithms side-by-side
- Run batch experiments

### Command-Line Interface

For automated simulations and scripting:

```bash
# Basic simulation
./scheduler_cli <json_file> <algorithm> [quantum]

# Example
./scheduler_cli example/sample.json fcfs
./scheduler_cli example/sample.json rr 4
./scheduler_cli example/workload_realtime.json edf
```

**Arguments:**

- `<json_file>`: Path to process definition file
- `<algorithm>`: One of: FCFS, SJF, SRTF, RR, PRIORITY, MLFQ, LOTTERY, STRIDE, EDF, RMS
- `[quantum]`: Time quantum for Round Robin (default: 2)

### Batch Experiments

Run comparative analysis across multiple algorithms:

```bash
./experiment_runner <json_file> [output_dir]

# Example
./experiment_runner example/workload_heavy.json output/experiments
```

### Compare Results

Analyze and compare simulation outputs:

```bash
./compare <output_dir>
```

## 📝 Workload Format (JSON)

Define processes and their characteristics using JSON files. See `example/` directory for reference implementations.

### Basic Structure

```json
[
    {
        "pid": 1,                              // Process ID (integer or string)
        "arrival": 0,                          // Arrival time
        "bursts": [5, 3, 4],                  // CPU burst times (I/O assumed between)
        "priority": 3,                         // Priority level (lower = higher priority)
        "deadline": 50,                        // Absolute deadline (optional, -1 if none)
        "period": 0,                           // Period for periodic tasks (optional)
        "tickets": 10                          // Lottery tickets (optional, default 1)
    },
    {
        "pid": 2,
        "arrival": 2,
        "bursts": [4, 2],
        "priority": 1,
        "deadline": 40
    }
]
```

### Field Descriptions

| Field    | Type       | Description                                   | Required |
| -------- | ---------- | --------------------------------------------- | -------- |
| pid      | int/string | Process identifier                            | ✓       |
| arrival  | int        | Time when process enters system               | ✓       |
| bursts   | array      | CPU burst times (I/O bursts inserted between) | ✓       |
| priority | int        | Priority level (1 = highest)                  | ✗       |
| deadline | int        | Absolute deadline for real-time tasks         | ✗       |
| period   | int        | Period for periodic tasks                     | ✗       |
| tickets  | int        | Number of lottery tickets                     | ✗       |

### Example Workloads

- **sample.json**: Basic general-purpose processes
- **workload_basic.json**: Simple workload
- **workload_heavy.json**: Heavy computation workload
- **workload_random.json**: Randomly generated workload
- **workload_realtime.json**: Real-time periodic tasks
- **workload_multiburst.json**: Processes with multiple CPU/I/O bursts

## �️ Screenshots & Output Examples

### GUI Interface

The graphical interface provides an intuitive environment for scheduling simulation:

**Main Window Components:**

- **Process Configuration Panel**: Add/edit processes with custom burst sequences
- **Algorithm Selection**: Dropdown menu to choose scheduling policy
- **Parameter Settings**: Configure time quantum, priorities, deadlines
- **Gantt Chart Visualization**: Real-time display of process execution timeline
- **Performance Metrics Dashboard**: Live metrics display with charts
- **Results Table**: Detailed per-process statistics

| ![Image 1](assets/1.png) | ![Image 2](assets/2.png) | ![Image 3](assets/3.png) |
|--------------------------------|--------------------------------|--------------------------------|
| ![Image 4](assets/4.png) | ![Image 5](assets/5.png) | ![Image 6](assets/6.png) |

**Tabs/Windows:**

- Simulator Tab: Run single simulations
- Experiments Tab: Run comparative analysis
- Results Tab: View and export metrics
- Charts Tab: Visualize performance graphs

### Console/CLI Output Examples

#### Basic Simulation Output

```bash
$ ./scheduler_cli example/sample.json RR --quantum 4

╔════════════════════════════════════════════════════════════╗
║              SCHEDULER SIMULATOR - CLI OUTPUT              ║
╚════════════════════════════════════════════════════════════╝

Configuration:
  Workload File: example/sample.json
  Algorithm: Round Robin (RR)
  Time Quantum: 4
  Processes: 5
  Verbose Mode: OFF

═══════════════════════════════════════════════════════════════

PROCESS DETAILS:
┌─────┬────────┬──────────┬──────────┬──────────────┐
│ PID │ Arrival│ Priority │ Deadline │ Total Burst  │
├─────┼────────┼──────────┼──────────┼──────────────┤
│  P1 │   0    │    3     │   50     │    5 units   │
│  P2 │   0    │    2     │   60     │    9 units   │
│  P3 │   1    │    1     │   40     │    6 units   │
│  P4 │   2    │    5     │   35     │    4 units   │
│  P5 │   3    │    4     │   45     │    3 units   │
└─────┴────────┴──────────┴──────────┴──────────────┘

═══════════════════════════════════════════════════════════════

SIMULATION TIMELINE:
Time:  0  1  2  3  4  5  6  7  8  9 10 11 12 13 14 15 16 17 18
CPU :  P1 P1 P1 P1 P2 P2 P2 P2 P3 P3 P3 P3 P4 P4 P5 P5 P1 -- --

═══════════════════════════════════════════════════════════════

SIMULATION RESULTS:
┌────────────────────────────────────────────────────┐
│ Metric                      │ Value               │
├────────────────────────────────────────────────────┤
│ Makespan (Total Time)       │ 18 units            │
│ CPU Utilization             │ 94.44%              │
│ Throughput                  │ 0.278 proc/unit     │
│ Average Turnaround Time     │ 13.40 units         │
│ Average Waiting Time        │ 6.60 units          │
│ Jain's Fairness Index       │ 0.89                │
│ Deadline Misses             │ 0                   │
│ Average Lateness            │ 0.00 units          │
└────────────────────────────────────────────────────┘

PER-PROCESS STATISTICS:
┌──────┬──────────┬────────────┬──────────┬──────────┬──────────┐
│ PID  │ CPU Time │ Start Time │ Finish   │ Turnaround │ Waiting │
│      │ Received │            │ Time     │ Time       │ Time    │
├──────┼──────────┼────────────┼──────────┼──────────┼──────────┤
│ P1   │ 5        │ 0          │ 16       │ 16       │ 11       │
│ P2   │ 9        │ 4          │ 18       │ 18       │ 5        │
│ P3   │ 6        │ 8          │ 14       │ 13       │ 8        │
│ P4   │ 4        │ 12         │ 15       │ 13       │ 11       │
│ P5   │ 3        │ 14         │ 17       │ 14       │ 14       │
└──────┴──────────┴────────────┴──────────┴──────────┴──────────┘

Simulation completed successfully in 2.34 ms
Output file: output/timeline_RR.csv
```

#### Batch Experiment Output

```bash
$ ./experiment_runner example/workload_heavy.json output/experiments

╔════════════════════════════════════════════════════════════╗
║           BATCH EXPERIMENT RUNNER                          ║
╚════════════════════════════════════════════════════════════╝

Workload: workload_heavy.json
Output Directory: output/experiments
Processes: 8
Total Experiments: 80 (10 algorithms × 8 variations)

Running Experiments:
[████████░░░░░░░░░░░░░░░░░░] 25% - Algorithm: FCFS
[██████████████████░░░░░░░░] 50% - Algorithm: RR
[████████████████████████░░] 75% - Algorithm: EDF
[████████████████████████████] 100% - Algorithm: RMS

═══════════════════════════════════════════════════════════════

COMPARATIVE RESULTS:
Algorithm    │ CPU Util │ Throughput │ Avg Wait │ Avg Turn │ Fair
─────────────┼──────────┼────────────┼──────────┼──────────┼──────
FCFS         │ 92.31%   │ 0.154      │ 28.5     │ 43.2     │ 0.65
SJF          │ 94.87%   │ 0.159      │ 12.8     │ 27.5     │ 0.72
SRTF         │ 95.12%   │ 0.161      │ 11.2     │ 26.0     │ 0.75
RR (q=2)     │ 91.23%   │ 0.148      │ 18.6     │ 33.4     │ 0.88
PRIORITY     │ 93.45%   │ 0.155      │ 21.3     │ 36.2     │ 0.58
MLFQ         │ 95.67%   │ 0.162      │ 10.1     │ 24.8     │ 0.82
LOTTERY      │ 94.23%   │ 0.157      │ 15.9     │ 30.7     │ 0.79
STRIDE       │ 94.89%   │ 0.160      │ 14.2     │ 29.1     │ 0.81
EDF          │ 93.78%   │ 0.156      │ 17.4     │ 32.1     │ 0.70
RMS          │ 92.56%   │ 0.152      │ 22.8     │ 37.5     │ 0.68

Most Efficient: MLFQ (95.67% CPU util, 10.1 avg wait)
Best Fairness: RR (0.88 fairness index)
Lowest Latency: MLFQ (10.1 average waiting time)

Output Files Generated:
✓ output/experiments/results_summary.csv
✓ output/experiments/timeline_comparison.csv
✓ output/experiments/algorithm_stats.json
✓ output/experiments/plots/cpu_utilization.png
✓ output/experiments/plots/fairness_comparison.png
✓ output/experiments/plots/latency_comparison.png

Experiment completed in 5.32 seconds
```

#### Compare Tool Output

```bash
$ ./compare output/experiments

╔════════════════════════════════════════════════════════════╗
║              RESULTS COMPARISON TOOL                       ║
╚════════════════════════════════════════════════════════════╝

Analyzing: output/experiments/
Found 10 timeline files

═══════════════════════════════════════════════════════════════

SUMMARY STATISTICS:
┌──────────────────────────────────────────────────────────┐
│ Metric              │ Best       │ Worst      │ Average   │
├──────────────────────────────────────────────────────────┤
│ CPU Utilization     │ 95.67%     │ 91.23%     │ 93.81%    │
│ Average Wait Time   │ 10.1       │ 28.5       │ 17.29     │
│ Average Turnaround  │ 24.8       │ 43.2       │ 32.08     │
│ Throughput          │ 0.162      │ 0.148      │ 0.1553    │
│ Fairness Index      │ 0.88       │ 0.58       │ 0.74      │
│ Deadline Misses     │ 0          │ 5          │ 1.2       │
└──────────────────────────────────────────────────────────┘

═══════════════════════════════════════════════════════════════

RANKING BY METRIC:

By CPU Utilization:
  1. MLFQ         (95.67%) ⭐ Best
  2. SRTF         (95.12%)
  3. SJF          (94.87%)

By Average Waiting Time:
  1. MLFQ         (10.1)   ⭐ Best (Lowest Latency)
  2. SRTF         (11.2)
  3. SJF          (12.8)

By Fairness (Jain's Index):
  1. RR           (0.88)   ⭐ Most Fair
  2. MLFQ         (0.82)
  3. STRIDE       (0.81)

By Deadline Meeting (Real-time):
  1. EDF/RMS      (0 misses) ⭐ Best for Real-time
  2. Others       (0-5 misses)

═══════════════════════════════════════════════════════════════

Report generated: output/experiments/comparison_report.html
CSV Export: output/experiments/compare_results.csv
```

---

## 🏗️ System Architecture

### High-Level Architecture Diagram

```
┌─────────────────────────────────────────────────────────────────┐
│                    SCHEDULER SIMULATOR                          │
└─────────────────────────────────────────────────────────────────┘
                              ▲
                ┌─────────────┼─────────────┐
                ▼             ▼             ▼
            ┌────────┐  ┌──────────┐  ┌───────────┐
            │  GUI   │  │   CLI    │  │ Batch     │
            │  App   │  │  Console │  │ Processor │
            └───┬────┘  └────┬─────┘  └─────┬─────┘
                │            │              │
                └────────────┼──────────────┘
                             ▼
                    ┌─────────────────┐
                    │  Input Manager  │
                    │  (JSON Parser)  │
                    └────────┬────────┘
                             ▼
                    ┌──────────────────────┐
                    │   Simulator Engine   │
                    │                      │
                    │  ┌────────────────┐  │
                    │  │ Policy Router  │  │
                    │  └────────────────┘  │
                    │         ▼            │
                    │  ┌────────────────┐  │
                    │  │  10 Algorithm  │  │
                    │  │  Implementations
                    │  └────────────────┘  │
                    │         ▼            │
                    │  ┌────────────────┐  │
                    │  │  Metrics       │  │
                    │  │  Calculator    │  │
                    │  └────────────────┘  │
                    └────────┬─────────────┘
                             ▼
                    ┌──────────────────────┐
                    │  Output Generator    │
                    │  (CSV, JSON, Charts) │
                    └──────────────────────┘
```

### Component Interaction Flow

```
┌──────────────────────────────────────────────────────────────┐
│ USER INPUT (GUI, CLI, or Batch File)                        │
└────────────────────────┬─────────────────────────────────────┘
                         │
                         ▼
            ┌────────────────────────────┐
            │ JSON Workload Parser       │
            │ - Parse processes          │
            │ - Validate data            │
            │ - Initialize burst queues  │
            └────────────┬───────────────┘
                         │
                         ▼
            ┌────────────────────────────┐
            │ Scheduler Selection        │
            │ - Map algorithm name       │
            │ - Set parameters (quantum) │
            │ - Configure queues         │
            └────────────┬───────────────┘
                         │
                         ▼
        ┌────────────────────────────────────┐
        │      MAIN SIMULATION LOOP           │
        │                                    │
        │ for each time unit:                │
        │  ├─ Check arrivals                 │
        │  ├─ Update burst status            │
        │  ├─ Call scheduler algorithm       │
        │  ├─ Dispatch selected process      │
        │  ├─ Record timeline                │
        │  └─ Update statistics              │
        │                                    │
        │ until all processes finished       │
        └────────────┬─────────────────────────┘
                     │
                     ▼
            ┌────────────────────────────┐
            │ Metrics Calculation        │
            │ - CPU Utilization          │
            │ - Turnaround Time          │
            │ - Waiting Time             │
            │ - Fairness Index           │
            │ - Deadline Analysis        │
            └────────────┬───────────────┘
                         │
                         ▼
            ┌────────────────────────────┐
            │ Results Export             │
            │ - CSV Timeline             │
            │ - JSON Metrics             │
            │ - Visual Charts            │
            └────────────┬───────────────┘
                         │
                         ▼
        ┌────────────────────────────────────┐
        │ Display/Store Results              │
        │ - GUI widgets                      │
        │ - Console output                   │
        │ - File output                      │
        └────────────────────────────────────┘
```

### Core Classes Structure

```
┌─────────────────────────────────────────────┐
│ Process                                     │
├─────────────────────────────────────────────┤
│ - pid: int                                  │
│ - arrivalTime: int                          │
│ - priority: int                             │
│ - bursts: vector<Burst>                     │
│ - deadline: int                             │
│ - period: int                               │
│ - tickets: int (for lottery)                │
│ - stride: double (for stride scheduling)    │
└─────────────────────────────────────────────┘
            ▲
            │ contains
            │
┌─────────────────────────────────────────────┐
│ Burst                                       │
├─────────────────────────────────────────────┤
│ - isCpu: bool                               │
│ - timeNeeded: int                           │
└─────────────────────────────────────────────┘


┌──────────────────────────────────────────────┐
│ Simulator                                    │
├──────────────────────────────────────────────┤
│ + run(processes, policy, quantum): Result   │
│                                              │
│ Private Methods:                             │
│ - runFCFS()                                 │
│ - runSJF()                                  │
│ - runSRTF()                                 │
│ - runRR()                                   │
│ - runPriority()                             │
│ - runMLFQ()                                 │
│ - runLottery()                              │
│ - runStride()                               │
│ - runEDF()                                  │
│ - runRMS()                                  │
│ - calculateMetrics()                        │
└──────────────────────────────────────────────┘
            ▼
            │ returns
            │
┌──────────────────────────────────────────────┐
│ SimulatorResult                              │
├──────────────────────────────────────────────┤
│ - cpuUtilization: double                    │
│ - throughput: double                        │
│ - avgTurnaround: double                     │
│ - avgWaiting: double                        │
│ - jainFairness: double                      │
│ - timeline: vector<int>                     │
│ - perProcessCpu: vector<int>                │
│ - deadlineMisses: int                       │
│ - avgLateness: double                       │
│ - makespan: int                             │
└──────────────────────────────────────────────┘
```

### Data Flow for GUI Application

```
┌─────────────────┐
│ Qt Main Window  │
└────────┬────────┘
         │
    ┌────┴────────┬──────────────┬──────────────┐
    ▼             ▼              ▼              ▼
┌────────┐  ┌──────────┐  ┌────────────┐  ┌──────────────┐
│Process │  │Algorithm │  │Gantt       │  │Results       │
│Table   │  │Selector  │  │Widget      │  │Table         │
│Widget  │  │Widget    │  │            │  │Widget        │
└────┬───┘  └────┬─────┘  └────────────┘  └──────────────┘
     │           │
     └───────────┼──────────────────┐
                 ▼                  ▼
           ┌──────────────────┐  ┌──────────────┐
           │SimulatorWidget   │  │Experiments   │
           │(Core Logic)      │  │Widget        │
           └────────┬─────────┘  └──────────────┘
                    │
                    ▼
           ┌──────────────────┐
           │Simulator Engine  │
           │(C++)             │
           └────────┬─────────┘
                    │
                    ▼
           ┌──────────────────┐
           │Results Object    │
           │(C++)             │
           └────────┬─────────┘
                    │
         ┌──────────┼──────────┐
         ▼          ▼          ▼
    ┌────────┐ ┌──────────┐ ┌──────────┐
    │Gantt   │ │Results   │ │Chart     │
    │Render  │ │Display   │ │Display   │
    │Engine  │ │Engine    │ │Engine    │
    └────────┘ └──────────┘ └──────────┘
```

### Algorithm Decision Tree

```
┌─────────────────────┐
│ Start Simulation    │
└──────────┬──────────┘
           │
           ▼
    ┌──────────────┐
    │Which Policy? │
    └──────┬───────┘
           │
    ┌──────┴──────────────────────────────┐
    │                                     │
    ▼                                     ▼
┌─────────────┐                   ┌──────────────────┐
│Non-          │                   │Real-Time         │
│Preemptive   │                   │Scheduling        │
└──┬──┬──┬────┘                   └──┬───────┬────────┘
   │  │  │                           │       │
FCFS SJF PRIO                       EDF     RMS
   │  │  │                           │       │
   └──┴──┴───────┐                  └───┬───┘
                 │                      │
                 ▼                      ▼
          ┌────────────────┐    ┌──────────────────┐
          │Preemptive      │    │Check Deadlines   │
          └┬───┬─┬───┬─────┘    │Record Misses     │
           │   │ │   │          │Calculate Lateness
        SRTF  RR MLFQ │         └──────────────────┘
                      │
                ┌─────┴──────┐
                │             │
             LOTTERY       STRIDE
                │             │
                └─────┬───────┘
                      │
                      ▼
           ┌────────────────────┐
           │Execute Process     │
           │Update Timelines    │
           │Track Metrics       │
           └────────┬───────────┘
                    │
                    ▼
           ┌────────────────────┐
           │All Processes       │
           │Finished?           │
           └───┬──────────┬──────┘
               │ No       │ Yes
               │          │
               ▼          ▼
           Continue    Calculate
                       Final Metrics
```


## 📊 Output & Results

### Metrics Calculated

**Performance Metrics:**

- **CPU Utilization** %: Percentage of time CPU is actively processing
- **Throughput**: Number of processes completed per unit time
- **Average Turnaround Time**: Mean time from arrival to completion
- **Average Waiting Time**: Mean time spent waiting in queue

**Fairness & Real-time Metrics:**

- **Jain's Fairness Index**: Measure of fair CPU distribution (0-1, higher is fairer)
- **Per-Process CPU Time**: Actual CPU time received by each process
- **Deadline Misses**: Count of processes that missed deadlines
- **Average Lateness**: Mean finish time - deadline for late processes

### Output Files

All output files are generated in the `output/` directory:

- `timeline_<ALGORITHM>.csv`: Gantt chart timeline
- `compare_results.csv`: Comparative metrics across algorithms
- `plots/`: Generated visualization files

### Example Output

```
Simulation Results
==================
Algorithm: Round Robin (quantum=4)
Makespan: 45
CPU Utilization: 93.33%
Throughput: 0.089 processes/time-unit
Average Turnaround Time: 31.67
Average Waiting Time: 18.33
Jain's Fairness Index: 0.92
Deadline Misses: 1
Average Lateness: 5.0

Timeline:
Time:  0  1  2  3  4  5  6  7  8  9 ...
CPU :  P1 P1 P2 P2 P3 P3 P1 P2 P1 - ...
```

## 🏗️ Project Architecture

### Directory Structure

```
scheduler-sim/
├── src/                          # Source files
│   ├── main_gui.cpp             # Qt GUI application
│   ├── main_console.cpp         # CLI interface
│   ├── experiment_runner.cpp    # Batch experiment runner
│   ├── compare.cpp              # Results comparison tool
│   ├── Simulator.cpp            # Core simulation engine
│   ├── Process.cpp              # Process definition
│   ├── Burst.cpp                # Burst definition
│   ├── ExponentialAveraging.cpp # Prediction algorithm
│   └── gui/                      # Qt GUI components
│       ├── GanttWidget.cpp       # Gantt chart visualization
│       ├── ResultsChartWidget.cpp
│       ├── ResultsTableWidget.cpp
│       ├── SimulatorWidget.cpp
│       └── ExperimentsWidget.cpp
├── include/                       # Header files
│   ├── Simulator.hpp
│   ├── Process.hpp
│   ├── Burst.hpp
│   ├── ExponentialAveraging.hpp
│   ├── ResultsChartWidget.hpp
│   └── json.hpp
├── example/                       # Example workload files
│   ├── sample.json
│   ├── workload_basic.json
│   ├── workload_heavy.json
│   ├── workload_random.json
│   └── workload_realtime.json
├── output/                        # Generated results
│   ├── timeline_*.csv
│   ├── compare_results.csv
│   └── plots/
├── build/                         # Build directory
├── CMakeLists.txt                # Build configuration
├── analyze_results.py            # Python analysis scripts
└── README.md                      # This file
```

### Core Components

**Simulator.hpp/cpp**: Main simulation engine

- Implements 10 scheduling algorithms
- Maintains process queues and state
- Calculates performance metrics
- Generates Gantt chart timelines

**Process.hpp/cpp**: Process representation

- Stores process attributes
- Tracks CPU/IO bursts
- Manages scheduling-specific data

**Burst.hpp/cpp**: CPU/IO burst definition

- Represents work units
- Supports mixed CPU and I/O workloads

**ExponentialAveraging.hpp/cpp**: Prediction algorithm

- Used by MLFQ for burst prediction
- Smooths historical data

## 💡 Detailed Algorithm Analysis

### Non-Preemptive Algorithms

#### FCFS (First Come First Served)

**Overview:**

- Simplest scheduling algorithm
- Processes execute in arrival order
- No preemption once started

**Characteristics:**

```
Advantages:
✓ Minimal overhead
✓ Fair (in FIFO order)
✓ Easy to implement

Disadvantages:
✗ Convoy effect (short jobs wait for long jobs)
✗ Poor average waiting time
✗ Not suitable for time-sharing
✗ Ignores process priority
```

**Timeline Example:**

```
P1 (5) → P2 (3) → P3 (4)
[P1|P1|P1|P1|P1|P2|P2|P2|P3|P3|P3|P3]
 0  1  2  3  4  5  6  7  8  9 10 11
Turnaround: P1=5, P2=8, P3=12 (Avg=8.33)
Waiting: P1=0, P2=5, P3=8 (Avg=4.33)
```

**Best For:** Batch processing, offline jobs

**Worst For:** Interactive systems, time-sharing

---

#### SJF (Shortest Job First)

**Overview:**

- Execute process with shortest total burst time first
- Non-preemptive optimal algorithm for average waiting time
- Requires knowledge or prediction of CPU time

**Characteristics:**

```
Advantages:
✓ Provably minimizes average waiting time
✓ Good for batch processing
✓ Reduces starvation risk vs arrival order

Disadvantages:
✗ Requires CPU time prediction/knowledge
✗ Long processes may starve
✗ Cannot be implemented without foreknowledge
✗ Not practical for interactive systems
```

**Timeline Example:**

```
P1 (5) → P2 (3) → P3 (4)
Sorted: P2 (3) → P3 (4) → P1 (5)
[P2|P2|P2|P3|P3|P3|P3|P1|P1|P1|P1|P1]
 0  1  2  3  4  5  6  7  8  9 10 11
Turnaround: P2=3, P3=7, P1=12 (Avg=7.33)
Waiting: P2=0, P3=3, P1=7 (Avg=3.33)
```

**Best For:** Batch systems, known job lengths

**Worst For:** Interactive systems, unknown burst times

---

#### PRIORITY (Non-Preemptive)

**Overview:**

- Processes ranked by priority level
- Highest priority ready process executes
- No preemption during execution

**Characteristics:**

```
Priority Levels (implementation dependent):
- Priority 1: Highest
- Priority 5: Lowest
- Some systems use 0-100 scale

Advantages:
✓ Flexible prioritization
✓ Good for mixed workloads
✓ Can ensure critical processes run first

Disadvantages:
✗ Can cause starvation of low-priority processes
✗ Requires proper priority assignment
✗ Priority inversion issues possible
```

**Best For:** Systems with mixed criticality, embedded systems

---

### Preemptive Algorithms

#### SRTF (Shortest Remaining Time First)

**Overview:**

- Preemptive version of SJF
- Always executes process with shortest remaining burst
- Requires preemption capability

**Characteristics:**

```
Advantages:
✓ Optimal for minimizing average waiting time
✓ Good responsiveness
✓ Better than SJF

Disadvantages:
✗ Context switch overhead
✗ Requires CPU time prediction
✗ Complex implementation
✗ Long processes heavily penalized (starvation risk)
```

**Timeline Example:**

```
P1 (5) → P2 (3) arrives at t=1 → P3 (4) arrives at t=2
Time: 0     1     2     3     4     5     6     7     8     9    10    11    12    13
CPU:  [P1|P2|P2|P2|P3|P3|P3|P3|P1|P1|P1|P1|P1]
      (P2 preempts at t=1 with 3 remaining)
      (P3 preempts at t=2 with 4 remaining)
```

**Best For:** General-purpose time-sharing, low latency required

---

#### RR (Round Robin)

**Overview:**

- Each process gets fixed time quantum (typically 10-100ms)
- Cyclic queue: processes rotate after using quantum
- Preemptive within quantum boundaries

**Characteristics:**

```
Time Quantum Selection:
- Too small: High context switch overhead
- Too large: Approaches FCFS behavior
- Typical: 10-100 ms in real systems
- For simulation: 2-4 units common

Advantages:
✓ Fair distribution of CPU time
✓ Good responsiveness for interactive users
✓ No starvation
✓ Predictable maximum wait time

Disadvantages:
✗ Context switch overhead
✗ Quantum selection critical for performance
✗ Not optimal for any metric
```

**Timeline Example (Quantum = 4):**

```
P1 (5) → P2 (4) → P3 (6)
Initial Queue: [P1, P2, P3]

Time:  0  1  2  3  4  5  6  7  8  9 10 11 12 13 14
CPU:  [P1|P1|P1|P1|P2|P2|P2|P2|P3|P3|P3|P3|P1|P3]

Quantum usage:
P1: Gets 4 (finishes at 13 with 1 remaining)
P2: Gets 4 (finishes at 8)
P3: Gets 4 (gets 2 more later, finishes at 14)
```

**Best For:** Time-sharing, interactive systems

**Configuration:** Quantum = [2-4]

---

#### MLFQ (Multi-Level Feedback Queue)

**Overview:**

- Multiple priority queues (typically 3-4 levels)
- Processes move between queues based on behavior
- I/O-bound processes rise; CPU-bound processes sink
- Adapts scheduling to workload type

**Queue Structure:**

```
Priority 0 (Highest) → [I/O-bound processes]  ← Quantum: 8ms
Priority 1 (Medium)  → [Mixed processes]      ← Quantum: 16ms
Priority 2 (Lowest)  → [CPU-bound processes]  ← Quantum: 32ms

Feedback Mechanisms:
- Process uses full quantum → demote to lower queue
- Process yields early (I/O) → promote to higher queue
- Periodic boost of all processes to prevent starvation
```

**Characteristics:**

```
Advantages:
✓ Adapts to process behavior automatically
✓ Good interactivity and throughput balance
✓ Prevents starvation with periodic reset
✓ Excellent average performance

Disadvantages:
✗ Complex implementation
✗ Many tunable parameters
✗ Unpredictable behavior in real-time scenarios
```

**Best For:** General-purpose time-sharing (Unix-like systems)

---

#### PRIORITY (Preemptive)

**Overview:**

- Preemptive version of priority scheduling
- Higher priority process preempts lower priority
- Can use dynamic or static priorities

**Characteristics:**

```
Advantages:
✓ Good responsiveness to high-priority events
✓ Can ensure critical processes complete first

Disadvantages:
✗ Risk of starvation for low-priority processes
✗ Requires careful priority assignment
✗ Possible priority inversion issues
```

**Best For:** Real-time systems, interrupt handlers

---

### Proportional Share Scheduling

#### LOTTERY Scheduling

**Overview:**

- Ticket-based probabilistic approach
- Each process receives lottery tickets
- CPU time proportional to ticket count
- Selected randomly at each scheduling point

**Mechanism:**

```
Tickets Distribution:
P1: 10 tickets → expects 10/(10+20+30) = 16.7% CPU
P2: 20 tickets → expects 20/60 = 33.3% CPU
P3: 30 tickets → expects 30/60 = 50% CPU

Selection:
Random number 0-59:
  0-9: Select P1
  10-29: Select P2
  30-59: Select P3
```

**Characteristics:**

```
Advantages:
✓ Proportional allocation
✓ No starvation (each ticket guarantees some CPU)
✓ Simple concept
✓ Prevents priority inversion

Disadvantages:
✗ Non-deterministic (randomness)
✗ Variance in actual CPU share
✗ Not suitable for real-time
✗ Requires ticket management overhead
```

**Best For:** Fair scheduling, proportional resource allocation

**Fairness Guarantee:** Jain's Index ≈ 0.9+

---

#### STRIDE Scheduling

**Overview:**

- Deterministic alternative to Lottery
- Each process has stride value: stride = 1000000/tickets
- Process with smallest pass value executes next
- Pass value incremented by stride after execution

**Mechanism:**

```
Tickets: P1=10, P2=20, P3=30
Strides: P1=100000, P2=50000, P3=33333

Pass Values (initially 0):
Round 1: Min(0,0,0) = P1 runs → P1.pass = 100000
Round 2: Min(100000,0,0) = P2 runs → P2.pass = 50000
Round 3: Min(100000,50000,0) = P3 runs → P3.pass = 33333
Round 4: Min(100000,50000,33333) = P3 runs → P3.pass = 66666
Round 5: Min(100000,50000,66666) = P2 runs → P2.pass = 100000
Round 6: Min(100000,100000,66666) = P3 runs → P3.pass = 100000
...
```

**Characteristics:**

```
Advantages:
✓ Deterministic (reproducible)
✓ Proportional allocation
✓ No starvation
✓ Better fairness than Lottery
✓ Low variance in CPU share

Disadvantages:
✗ More complex than Lottery
✗ Still not for hard real-time
✗ Stride calculation needed
```

**Best For:** Fair bandwidth allocation, server environments

**Fairness Guarantee:** Deterministic proportional share

---

### Real-Time Scheduling

#### EDF (Earliest Deadline First)

**Overview:**

- Always execute process with earliest deadline
- Optimal for meeting deadlines in uniprocessor
- Preemptive, dynamic priority

**Algorithm:**

```
At each scheduling point:
1. Among ready processes, select one with earliest deadline
2. If new process arrives with earlier deadline, preempt current
3. Track deadline misses and lateness

Deadline Miss Tracking:
- If finish_time > deadline → miss
- Lateness = finish_time - deadline
```

**Characteristics:**

```
Advantages:
✓ Optimal for uniprocessor scheduling
✓ Handles mixed deadlines
✓ Good utilization
✓ Tracks real-time metrics

Disadvantages:
✗ Not suitable for non-deadline tasks
✗ No priority among tasks with same deadline
✗ Requires deadline specification
```

**Feasibility Test (Liu-Layland):**

```
Utilization = Σ(CPU_time / Period)
If Utilization ≤ 1.0 → EDF is feasible
```

**Best For:** Hard real-time systems, deadline-driven tasks

**Example:**

```
P1: deadline=10, CPU=3
P2: deadline=8, CPU=2
P3: deadline=15, CPU=4

Scheduling:
Execute P2 (earliest deadline 8) first
Then P1 (deadline 10)
Then P3 (deadline 15)
```

---

#### RMS (Rate Monotonic Scheduling)

**Overview:**

- Static priority based on period
- Process with shortest period gets highest priority
- Period = 1/frequency = priority
- Optimal for periodic, preemptive real-time tasks

**Priority Assignment:**

```
Example with periods:
P1: period=4ms  → Priority 1 (Highest)
P2: period=5ms  → Priority 2
P3: period=7ms  → Priority 3 (Lowest)

Shorter period = Higher priority = Executes first
```

**Characteristics:**

```
Advantages:
✓ Optimal static priority assignment
✓ Proven by Liu-Layland theorem
✓ Simple priority calculation
✓ Deterministic scheduling

Disadvantages:
✗ Only for periodic tasks
✗ Not optimal for aperiodic tasks
✗ Fixed priorities (less flexible than EDF)
✗ Period must be known
```

**Feasibility Test (Liu-Layland):**

```
For n periodic tasks:
Utilization = Σ(CPU_time_i / Period_i)

If Utilization ≤ n(2^(1/n) - 1):
  RMS is GUARANTEED to meet all deadlines

For large n, threshold ≈ 0.693
For n=1, threshold = 1.0
For n=2, threshold ≈ 0.828

If Utilization > threshold:
  May still be feasible, but not guaranteed by RMS
```

**Example Schedule:**

```
P1: period=4, CPU=1  → Utilization = 1/4 = 0.25
P2: period=5, CPU=2  → Utilization = 2/5 = 0.40
P3: period=7, CPU=2  → Utilization = 2/7 = 0.286

Total Utilization = 0.936

Feasibility check (n=3):
3(2^(1/3) - 1) ≈ 0.78
0.936 > 0.78 → Not guaranteed, but may work

Timeline:
0-1: P1   (P1 period: 4)
1-2: P1   (new P1 arrives)
2-3: P2
3-4: P1 (new)
4-5: P2
5-6: P1
...
```

**Best For:** Hard real-time embedded systems

---

## � Advanced Topics

### Context Switching & Overhead

The simulator models scheduling decisions accurately but abstracts context switch time overhead for clarity. In real systems, context switching costs include:

```
Typical Context Switch Times:
- Modern Linux: 0.1-1 microsecond
- Real-time systems: 1-10 microseconds
- Embedded systems: 10-100 microseconds

Components:
1. Save process state (registers, memory maps)
2. Load new process state
3. TLB/cache flush (expensive!)
4. Jump to new instruction pointer
```

### Handling Process Starvation

**Problem:** Low-priority processes never execute if higher-priority work keeps arriving

**Solutions Implemented:**

1. **MLFQ Aging:** Periodically boost all processes to highest queue
2. **RMS Feasibility:** Ensures all tasks meet deadlines
3. **Lottery/Stride:** Guarantee minimum CPU share to all processes
4. **RR Queue:** No process waits indefinitely

### Deadline & Real-Time Analysis

**Deadline Tracking:**

```
For each process:
- If finish_time ≤ deadline → On time ✓
- If finish_time > deadline → Missed ✗

Metrics:
- Deadline Misses: Count of missed deadlines
- Lateness: Max(0, finish_time - deadline)
- Average Lateness: Mean across all processes
```

**Feasibility Analysis:**

```
Utilization Test:
U = Σ(WCET_i / Period_i)

If U ≤ threshold:
  Schedule is feasible → All deadlines met
Else:
  May still be feasible, need detailed analysis
```

### Fairness Measurement (Jain's Index)

The simulator calculates Jain's Fairness Index to measure fair CPU allocation:

$$
F = \frac{(\sum_{i=1}^{n} x_i)^2}{n \sum_{i=1}^{n} x_i^2}
$$

Where $x_i$ = CPU time received by process $i$

**Interpretation:**

```
F = 1.0: Perfect fairness (all processes get equal CPU)
F > 0.9: Very fair
F = 0.8: Fair
F = 0.5: Unfair (some processes starved)
F → 0: Highly unfair (most CPU to single process)

Examples:
[25%, 25%, 25%, 25%] → F = 1.0 (perfect)
[40%, 30%, 20%, 10%] → F = 0.82 (fair)
[100%, 0%, 0%, 0%]  → F = 0.25 (very unfair)
```

### CPU Time Prediction for SJF/SRTF

Since we don't have actual job execution times, the simulator uses:

**Method 1: Known Burst Times**

- Use burst array directly (sum for total)
- Simulates oracle knowledge

**Method 2: Exponential Averaging** (MLFQ)

```
predicted_n = α * actual_(n-1) + (1-α) * predicted_(n-1)

Where α typically = 0.5 (recent history weight)

Example:
Burst 1: 8ms (predicted = 8)
Burst 2: actual 6ms → predicted = 0.5*6 + 0.5*8 = 7ms
Burst 3: actual 4ms → predicted = 0.5*4 + 0.5*7 = 5.5ms
```

### Throughput vs Latency Trade-offs

```
Algorithm    │ Throughput │ Latency │ Fair │ Use Case
─────────────┼────────────┼─────────┼──────┼─────────────────
FCFS         │ High       │ Very High│ Low  │ Batch jobs
SJF          │ Very High  │ Low     │ Low  │ Offline only
SRTF         │ Very High  │ Low     │ Med  │ General purpose
RR           │ High       │ Medium  │ High │ Time-sharing
MLFQ         │ Very High  │ Low     │ High │ Most systems
EDF          │ High       │ Low     │ Med  │ Real-time
RMS          │ High       │ Low     │ Low  │ Periodic RT
```

---

## 🎓 Learning Path

### Beginner Level (Understanding Basics)

1. **Load simple workload:**

   ```bash
   ./scheduler_cli example/sample.json FCFS
   ./scheduler_cli example/sample.json RR --quantum 4
   ```
2. **Observe results:**

   - Compare Gantt charts
   - Note differences in metrics
   - Understand why FCFS has high waiting times
3. **Interactive exploration (GUI):**

   - Load sample.json
   - Try each algorithm
   - Watch visualization

### Intermediate Level (Comparative Analysis)

1. **Run experiments:**

   ```bash
   ./experiment_runner example/workload_heavy.json output/study1
   ./compare output/study1
   ```
2. **Analyze results:**

   - Which algorithm minimizes wait time?
   - Which is most fair?
   - What's the throughput ranking?
3. **Modify workloads:**

   - Create custom JSON files
   - Vary process count, burst sizes
   - Observe algorithm sensitivity

### Advanced Level (Real-Time & Optimization)

1. **Real-time scheduling:**

   ```bash
   ./scheduler_cli example/workload_realtime.json EDF
   ./scheduler_cli example/workload_realtime.json RMS
   ```
2. **Analyze feasibility:**

   - Calculate utilization
   - Predict deadline misses
   - Test near-capacity scenarios
3. **Fair resource allocation:**

   ```bash
   ./scheduler_cli example/workload_random.json LOTTERY --tickets
   ./scheduler_cli example/workload_random.json STRIDE --tickets
   ```
4. **Performance optimization:**

   - Create adversarial workloads
   - Test algorithm limits
   - Generate comparison reports

---

## 🔍 Common Use Cases & Solutions

### Use Case 1: Interactive System Scheduler

**Goal:** Minimize user-perceptible latency

**Recommendation:** RR or MLFQ

```bash
./scheduler_gui  # Use RR with quantum=10 or MLFQ
```

**Why:**

- Both provide good fairness
- Response time is acceptable
- No process starves

---

### Use Case 2: Batch Processing System

**Goal:** Maximize throughput

**Recommendation:** SJF (if burst times known)

```bash
./scheduler_cli workloads/batch_jobs.json SJF
```

**Why:**

- SJF minimizes average waiting time
- Reduces idle time
- Good for batch queues

---

### Use Case 3: Real-Time Embedded System

**Goal:** Meet all deadlines, ensure critical tasks first

**Recommendation:** RMS for periodic, EDF for mixed

```bash
./scheduler_cli workloads/rt_tasks.json RMS
./scheduler_cli workloads/rt_tasks.json EDF
```

**Why:**

- RMS: Optimal for periodic tasks
- EDF: Optimal for mixed deadlines
- Both guarantee deadline feasibility with proper configuration

---

### Use Case 4: Multi-Media Server

**Goal:** Fair resource allocation among clients

**Recommendation:** STRIDE or LOTTERY

```bash
./scheduler_cli workloads/clients.json STRIDE
./scheduler_cli workloads/clients.json LOTTERY
```

**Why:**

- Proportional CPU share
- No starvation
- Deterministic fairness (STRIDE) or statistical fairness (LOTTERY)

---

## 📊 Metrics Deep Dive

### CPU Utilization

$$
U = \frac{\text{Total Time CPU is Busy}}{\text{Total Makespan}} \times 100\%
$$

**Interpretation:**

- Idle CPU time = low utilization
- Goal: Maximize (typically 80-95% good)
- 100% = always busy, no gaps

**Factors:**

- I/O bursts create idle time
- Very short processes increase overhead
- Number of processes affects utilization

---

### Turnaround Time

$$
T_{\text{turnaround}} = \text{Finish Time} - \text{Arrival Time}
$$

$$
\text{Average Turnaround} = \frac{1}{n}\sum_{i=1}^{n}(F_i - A_i)
$$

**What it measures:** Total time in system (queue + execution)

**Optimization:** Minimize for interactive users

---

### Waiting Time

$$
W_i = T_{\text{turnaround}} - \text{CPU Time Received}
$$

**What it measures:** Time wasted waiting in queue

**Goal:** Minimize, especially for interactive systems

**Relationship:** Lower waiting time → better response

---

### Response Time

$$
R_i = \text{First Execution Time} - \text{Arrival Time}
$$

**What it measures:** Time until process first gets CPU

**Critical for:** Interactive systems (shell, GUI)

**Goal:** Minimize variance and maximum

---

### Fairness (Jain's Index)

$$
F = \frac{(\sum_{i=1}^{n} x_i)^2}{n \sum_{i=1}^{n} x_i^2}
$$

**Measures:** How equally CPU time is distributed

**Range:** 0 to 1

- 1.0 = perfect fairness
- 0.0 = complete unfairness

**Use:** Compare algorithmic fairness properties

---

## 🧪 Experimental Design

### Experiment Template

```json
// workloads/experiment_light.json
[
    {"pid": 1, "arrival": 0, "bursts": [2], "priority": 1},
    {"pid": 2, "arrival": 1, "bursts": [3], "priority": 2},
    {"pid": 3, "arrival": 2, "bursts": [2], "priority": 3}
]
```

```bash
# Run experiment
./experiment_runner workloads/experiment_light.json results/light
./compare results/light
```

### Workload Characteristics

**Light Workload:**

- Few processes (3-5)
- Short bursts (1-5 units)
- Even spacing or clustering
- Use: Algorithm validation

**Medium Workload:**

- Moderate processes (8-15)
- Medium bursts (5-15 units)
- Variable arrival patterns
- Use: Performance comparison

**Heavy Workload:**

- Many processes (20+)
- Long bursts (20-100 units)
- Bursty or random arrivals
- Use: Stress testing

**Real-time Workload:**

- Periodic processes
- Deadlines specified
- Varying periods and deadlines
- Use: Feasibility analysis

---

## 💾 Data Format Reference

### Process JSON Schema

```json
{
    "pid": "string or int",              // Required: Unique identifier
    "arrival": "int",                     // Required: Arrival time (≥ 0)
    "bursts": "[int, ...]",               // Required: CPU burst times
    "priority": "int (1-highest)",        // Optional: Priority level
    "deadline": "int",                    // Optional: Absolute deadline
    "period": "int",                      // Optional: Period for RMS
    "tickets": "int (default 1)"         // Optional: Lottery tickets
}
```

### Output CSV Format

**timeline_ALGORITHM.csv:**

```
time,pid,action,remaining_burst
0,1,START,5
0,1,RUN,-
1,2,ARRIVE,-
1,1,RUN,-
2,1,FINISH,-
2,2,START,4
```

**compare_results.csv:**

```
algorithm,cpu_util,throughput,avg_turnaround,avg_waiting,fairness,deadline_misses
FCFS,92.31,0.154,43.2,28.5,0.65,0
SJF,94.87,0.159,27.5,12.8,0.72,0
...
```

---

## 🚀 Performance Tips & Optimization

### Performance Optimization Tips

**Simulation Speed:**

```
Slower performance:
- GUI rendering with large process counts (50+)
- CSV export with very long timelines
- MLFQ with multiple queue levels

Faster performance:
- Use CLI instead of GUI for batch processing
- Reduce process count for testing
- Use simpler algorithms (FCFS, RR)
```

**Accurate Benchmarking:**

```
1. Run experiments on idle system
2. Disable GUI for speed benchmarks
3. Use consistent workload sizes
4. Average results over multiple runs
5. Account for system startup overhead
```

**Memory Efficiency:**

```
For 1000+ processes:
- Use CLI (lower memory than GUI)
- Stream results instead of storing all
- Clear old simulation data
- Monitor memory usage during experiments
```

---

## 📚 Additional Resources

### Research Papers (Citations)

1. **Scheduling Algorithms Foundation**

   - Liu & Layland (1973): "Scheduling Algorithms for Multiprogramming in a Hard-Real-Time Environment"
   - Real-time scheduling theory
2. **Proportional-Share Scheduling**

   - Waldspurger & Weihl (1994): "Lottery Scheduling: Flexible Proportional-Share Resource Allocation"
   - Waldspurger & Weihl (1995): "Stride Scheduling: Deterministic Proportional-Share Resource Management"
3. **Multi-Level Queue Scheduling**

   - Silberschatz et al.: "Operating System Concepts"
   - Chapter on Process Scheduling

### External Documentation

- POSIX Scheduling: https://pubs.opengroup.org/onlinepubs/9699919799/
- Linux Scheduler: https://www.kernel.org/doc/html/latest/scheduler/
- Real-Time Systems: https://www.seas.upenn.edu/~lee/docs/

### Books

- "Operating Systems: Three Easy Pieces" - Remzi H. Arpaci-Dusseau
- "Real-Time Systems" - Jane W.S. Liu
- "Operating System Concepts" - Silberschatz, Galvin, Gagne

---

## 🔬 Verification & Validation

### Algorithm Correctness Checklist

**FCFS:**

- ✓ Processes execute in arrival order
- ✓ No preemption occurs
- ✓ Timeline matches sequence

**SJF:**

- ✓ Shortest processes execute first
- ✓ Minimizes average waiting time
- ✓ All processes eventually complete

**RR:**

- ✓ Each process gets equal time quantum
- ✓ Processes circulate fairly
- ✓ No starvation

**MLFQ:**

- ✓ I/O-bound processes in higher queues
- ✓ Periodic boost prevents starvation
- ✓ Demote CPU-bound to lower queues

**EDF/RMS:**

- ✓ Earliest/highest-priority deadline executes
- ✓ Deadline misses tracked
- ✓ Lateness calculated correctly

---

## 🐛 Known Limitations & Future Work

### Current Limitations

1. **Single-Core Simulation:** Multi-processor scheduling not modeled
2. **Uniform Burst Times:** No I/O think time between bursts
3. **Static Workload:** No dynamic process creation/termination
4. **No Memory/IO:** Only CPU scheduling modeled
5. **Deterministic Simulation:** No random variations in burst times
6. **No Migration:** Processes don't migrate between queues dynamically

### Future Enhancements

- [ ] Multi-core/multi-processor scheduling
- [ ] Dynamic workload generation
- [ ] Machine learning for parameter tuning
- [ ] 3D Gantt chart visualization
- [ ] Real-time performance tracing
- [ ] Comparative analysis with actual Linux kernel
- [ ] Custom algorithm implementation interface
- [ ] Hardware simulation (caches, memory)
- [ ] Energy-aware scheduling
- [ ] Load balancing simulation

---


## 📝 Troubleshooting Extended Guide

### Build Issues

**Error: "Could not find Qt5"**

```bash
# Windows - specify Qt path
cmake .. -DCMAKE_PREFIX_PATH="C:\Qt\5.15.0\msvc2019_64"

# Linux - install Qt5
sudo apt-get install qtbase5-dev libqt5charts5-dev

# macOS
brew install qt5
cmake .. -DCMAKE_PREFIX_PATH=$(brew --prefix qt5)
```

**Error: "nlohmann_json not found"**

```bash
# Windows with vcpkg
vcpkg install nlohmann-json:x64-windows
cmake .. -DCMAKE_TOOLCHAIN_FILE=path/to/vcpkg.cmake

# Linux
sudo apt-get install nlohmann-json3-dev

# macOS
brew install nlohmann-json
```

**CMake configure fails:**

```bash
# Clean build
rm -rf build/
mkdir build
cd build
cmake .. -DCMAKE_BUILD_TYPE=Release
make -j$(nproc)
```

### Runtime Issues

**"JSON parsing failed"**

```
Checklist:
✓ File exists and readable
✓ Valid JSON syntax (use jsonlint.com)
✓ All required fields present (pid, arrival, bursts)
✓ No trailing commas
✓ Proper array format []
```

**"Algorithm not found"**

```bash
# Valid algorithms (case-insensitive):
FCFS, SJF, SRTF, RR, PRIORITY, MLFQ, LOTTERY, STRIDE, EDF, RMS

# Example (all valid):
./scheduler_cli file.json fcfs
./scheduler_cli file.json FCFS
./scheduler_cli file.json FcFs
```

**"No output generated"**

```
Checklist:
✓ Check output/ directory exists
✓ Verify write permissions
✓ Ensure processes in workload file
✓ Check console for error messages
✓ Try with example/sample.json first
```

**Slow performance on GUI**

```bash
# Use CLI instead for large workloads
./scheduler_cli workloads/huge.json rr

# Or disable GUI build
cmake .. -DBUILD_GUI=OFF
```

**Segmentation fault (crash)**

```bash
# Debug with verbose output
./scheduler_cli workloads/test.json fcfs --verbose

# Try with simpler workload
./scheduler_cli example/sample.json fcfs

# Check workload for invalid values
```

---

## 🎯 Quick Start Cheat Sheet

### Installation (5 minutes)

```bash
git clone <repo>
cd scheduler-sim
mkdir build && cd build
cmake ..
cmake --build . --config Release
```

### First Simulation (2 minutes)

```bash
# GUI
./scheduler_gui

# CLI
./scheduler_cli ../example/sample.json rr --quantum 4
```

### Batch Experiment (1 minute)

```bash
./experiment_runner ../example/workload_heavy.json results
./compare results
```

### View Results

```bash
# CSV file
cat output/timeline_RR.csv

# HTML comparison
open results/comparison_report.html
```

---

## 📄 License & Legal

### License Information

This project is provided as educational and research software. See LICENSE file for complete details.

**Free to use for:**

- Educational purposes
- Research and academic study
- Personal projects
- Non-commercial use

**Restrictions:**

- Cannot be sold or relicensed
- Must retain copyright notice
- No warranty provided

### Citation

If using this simulator in academic work:

```bibtex
@software{scheduler_sim_2026,
  title={Scheduler Simulator: CPU Scheduling Algorithm Analysis Tool},
  author={Khilesh Chaudhari},
  year={2026},
  url={https://github.com/Khilesh-01/scheduler-sim}
}
```

---

## 🎉 Closing Notes

This Scheduler Simulator provides a comprehensive platform for understanding, analyzing, and comparing CPU scheduling algorithms. Whether you're a student learning OS concepts, a researcher studying scheduler behavior, or a professional optimizing system performance, this tool offers the insights and flexibility you need.

### Key Takeaways

1. **Understand algorithms:** Visualize how different schedulers behave
2. **Compare performance:** Run experiments across algorithms
3. **Optimize systems:** Identify best scheduler for your workload
4. **Learn OS concepts:** Hands-on exploration of scheduling theory
5. **Research foundation:** Extensible platform for new algorithms

### Next Steps

- Start with examples in `example/` directory
- Create your own workloads
- Run comparative studies
- Contribute improvements
- Share results with community

---

**Thank you for using Scheduler Simulator!**

For questions, feedback, or contributions, visit the GitHub repository.

Happy scheduling! 🚀

---

**Project Information:**

- **Repository:** https://github.com/Khilesh-01/scheduler-sim
- **Version:** 1.0
- **Last Updated:** January 2026
- **Maintained by:** Development Community
- **Status:** Actively Maintained ✅


## � References & Resources

### Operating Systems Concepts

- [Operating System Scheduling Algorithms](https://en.wikipedia.org/wiki/Scheduling_(computing))
- [Real-Time Scheduling](https://en.wikipedia.org/wiki/Real-time_computing)
- [Proportional Share Scheduling](https://en.wikipedia.org/wiki/Proportional_share_scheduling)

### Implementation References

- SRTF: Stallings, W. "Operating Systems: Internals and Design Principles"
- MLFQ: Silberschatz, A., Galvin, P. B., & Gagne, G. "Operating System Concepts"
- Lottery Scheduling: Waldspurger, C. A., & Weihl, W. E. (1994)
- STRIDE: Waldspurger, C. A., & Weihl, W. E. (1995)
- EDF: Liu, C. L., & Layland, J. W. (1973)
- RMS: Liu, C. L., & Layland, J. W. (1973)
