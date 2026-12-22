# OS APP — Operating Systems Core Algorithms Simulator

![C++17](https://img.shields.io/badge/C%2B%2B-17-00599C?logo=cplusplus&logoColor=white)
![Platform](https://img.shields.io/badge/Platform-Windows%20CLI-0078D6?logo=windows&logoColor=white)
![Course](https://img.shields.io/badge/Course-Operating%20Systems-0F766E)

An interactive C++17 command-line simulator for core Operating Systems algorithms, developed for the Operating Systems course at the Faculty of Engineering, **Helwan National University**.

Through a single `os_processes-->` prompt, you can manage processes, run six CPU scheduling policies with ASCII Gantt charts, compare three contiguous memory allocation strategies, and check deadlock safety with Banker's Algorithm.

---

## Features

- **Process Management**
  - Add, modify, delete, and display processes in a formatted table (`AT`, `BT`, `Priority`).
  - Input validation (`AT >= 0`, `BT >= 1`, `Priority >= 0`) and automatic ID re-indexing after deletion.
- **CPU Scheduling & ASCII Gantt Charts**
  - **FCFS** (First Come First Serve — non-preemptive)
  - **SJF** (Shortest Job First — non-preemptive)
  - **SRTF** (Shortest Remaining Time First — preemptive)
  - **Priority** (non-preemptive and preemptive; lower number = higher priority)
  - **Round Robin** (`RR <quantum>`) using a circular ready queue (`ready[MAX_PROCESSES]`)
  - Prints `AT`, `BT`, `CT`, `WT`, `TAT`, Average Waiting Time, Average Turnaround Time, merged adjacent segments, `IDLE` intervals, and a scaled ASCII Gantt chart.
- **Contiguous Memory Allocation**
  - **First Fit**, **Best Fit**, and **Worst Fit** against user-defined memory blocks and requests.
  - Tracks dynamic remaining space per block across requests and reports allocated vs. unallocated status.
- **Banker's Algorithm (Deadlock Avoidance)**
  - Supports dynamic process and resource dimensions (up to `7 x 5`).
  - Displays `A B C ...` column headers above Allocation, Maximum, Available, and Need matrices.
  - Validates numeric input, non-negative values, and `Maximum >= Allocation`, then reports a **Safe Sequence** or flags an **Unsafe State**.
  - Clears trailing input on every normal and early-return path so the CLI prompt appears exactly once.

---

## Project Structure

```text
OS-APP/
├── OS APP.cpp              # Complete C++17 simulator source (31 functions, line-numbered index at top)
├── OS APP.exe              # Prebuilt Windows executable
├── CPP TO EXE.txt          # Build command reference
├── OS APP Report.pdf       # 15-page project report (Helwan National University)
├── Terminal Screenshot/    # 13 sequential terminal captures demonstrating all commands
├── .gitignore
└── README.md
```

---

## Architecture & Limits

`OS APP.cpp` uses standard C++17 headers only (`<iostream>`, `<iomanip>`, `<algorithm>`, `<string>`, `<sstream>`, `<cctype>`) with fixed-capacity arrays and a line-numbered function index at the top of the file:

| Constant | Value | Purpose |
| :--- | :---: | :--- |
| `MAX_PROCESSES` | `7` | Maximum processes and circular ready queue slots |
| `MAX_SEGMENTS` | `100` | Maximum merged segments stored for the Gantt chart |
| `MAX_MEMORY_ITEMS` | `9` | Maximum memory blocks and memory requests |
| `MAX_RESOURCES` | `5` | Maximum resource types (`A`–`E`) in Banker's Algorithm |

---

## Build & Run

### Option 1: Run the Prebuilt Executable (Windows)
```powershell
& ".\OS APP.exe"
```

### Option 2: Compile from Source
Requires a C++17 compiler (`g++` / MinGW-w64). Exact command from [CPP TO EXE.txt](CPP%20TO%20EXE.txt):

```powershell
g++ -std=c++17 -o "OS APP" "OS APP.cpp"
```

Then run:
```powershell
& ".\OS APP.exe"
```

On Linux / macOS:
```bash
g++ -std=c++17 -o "OS APP" "OS APP.cpp" && "./OS APP"
```

---

## CLI Command Reference

Commands are case-insensitive and match `print_help()` in [OS APP.cpp](OS%20APP.cpp):

| Command | Description |
| :--- | :--- |
| `add process <arrival> <burst> [priority]` | Add a new process |
| `add block <size>` | Add a memory block |
| `add request <size>` | Add a memory request |
| `modify process <id> <arrival> <burst> [priority]` | Update an existing process |
| `delete process <id>` | Delete a process and re-index IDs |
| `run FCFS` | Run First Come First Serve |
| `run SJF` | Run Shortest Job First |
| `run SRTF` | Run Shortest Remaining Time First |
| `run Priority` | Run Priority (non-preemptive) |
| `run PriorityP` | Run Priority (preemptive) |
| `run RR <quantum>` | Run Round Robin with the given time quantum |
| `run FirstFit` / `BestFit` / `WorstFit` | Run contiguous memory allocation |
| `display processes` | Show the process table |
| `display memory` | Show memory blocks and requests |
| `reset memory` | Clear all memory blocks and requests |
| `banker` | Start interactive Banker's Algorithm check |
| `help` | List all available commands |
| `exit` or `quit` | Close the program |

---

## Quick Usage Examples

### CPU Scheduling Session
```text
add process 0 6 2
add process 1 3 1
add process 2 8 4
add process 3 2 3
display processes
run FCFS
run SJF
run SRTF
run Priority
run PriorityP
run RR 3
```

### Memory Allocation Session
```text
add block 100
add block 500
add block 200
add block 300
add block 600
add request 212
add request 417
add request 112
add request 426
run FirstFit
run BestFit
run WorstFit
```

---

## Terminal Screenshots

| 1. Launch Application | 2. Help Menu |
| :---: | :---: |
| ![Launch Application](Terminal%20Screenshot/1%20play%20app.png) | ![Help Menu](Terminal%20Screenshot/2%20help.png) |

| 3. Add & Modify Processes | 4. Display Processes |
| :---: | :---: |
| ![Add and Modify Processes](Terminal%20Screenshot/3%20add%20process%20and%20modify%20process.png) | ![Display Processes](Terminal%20Screenshot/4%20display%20processes.png) |

| 5. FCFS | 6. SJF |
| :---: | :---: |
| ![Run FCFS](Terminal%20Screenshot/5%20run%20FCFS.png) | ![Run SJF](Terminal%20Screenshot/6%20run%20SJF.png) |

| 7. SRTF | 8. Priority (Non-Preemptive) |
| :---: | :---: |
| ![Run SRTF](Terminal%20Screenshot/7%20run%20SRTF.png) | ![Run Priority](Terminal%20Screenshot/8%20run%20priority.png) |

| 9. Priority (Preemptive) | 10. Round Robin |
| :---: | :---: |
| ![Run Priority Preemptive](Terminal%20Screenshot/9%20run%20priorityp.png) | ![Run Round Robin](Terminal%20Screenshot/10%20run%20RR.png) |

| 11. Add Memory Blocks & Requests | 12. First Fit, Worst Fit & Best Fit |
| :---: | :---: |
| ![Add Block and Request](Terminal%20Screenshot/11%20add%20block%20and%20add%20request.png) | ![FirstFit WorstFit BestFit](Terminal%20Screenshot/12%20Firstfit%20and%20Worstfit%20and%20Bestfit.png) |

### 13. Banker's Algorithm
![Banker's Algorithm](Terminal%20Screenshot/13%20banker.png)

---

## Report

Full documentation (15 pages): [OS APP Report.pdf](OS%20APP%20Report.pdf)

---

## Course & Team

- **University:** Helwan National University — Faculty of Engineering
- **Course:** Operating Systems
- **Supervisor:** Dr. Samar Ashraf

**Team Members:**
- Abdelrahman Mohamed Nagah Ibrahem
- Alaa Gamal Arafa Ali
- Mohamed Masoud Mohamed Abdelrahman
- Habibatallah Mohamed Khalifa El-Senousy
- Kareem Khaled Mahmoud Abdellatif
