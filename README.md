# Concurrent Disk I/O Request Scheduling and Starvation Prevention System

**Architecture:** Python GUI + C++20 simulation engine. The GUI is presentation only; scheduling, queues, synchronization, starvation prevention, cache, interrupt handling, and metrics are implemented in C++.

## Requirements
- Windows 10/11
- Python 3.10+ (Tkinter is included with standard Python installers)
- C++20 compiler: Visual Studio 2022 (Desktop development with C++) **or** MinGW-w64 g++
- CMake 3.20+

## Build the C++ engine (Windows)
Open PowerShell in this project folder:

```powershell
cmake -S cpp -B cpp/build
cmake --build cpp/build --config Release
```

The executable will be at one of these locations:
- `cpp/build/Release/disk_engine.exe` (Visual Studio generator)
- `cpp/build/disk_engine.exe` (MinGW generator)

The Python GUI searches both locations.

If using MinGW directly:
```powershell
cmake -S cpp -B cpp/build -G "MinGW Makefiles"
cmake --build cpp/build
```

## Run
```powershell
python gui/main.py
```
Or double-click `run_gui.bat` after building the C++ engine.

## What happens when Run is clicked?
1. Python GUI serializes the workload into a simple text protocol.
2. It starts the compiled C++ executable as a subprocess.
3. C++ runs the scheduling simulation and returns execution rows and metrics.
4. Python displays those results. Python does **not** implement scheduling algorithms.

## Team ownership
- `team_work/abdul_rehman/`: request model/generation, queue, FCFS and SSTF.
- `team_work/talal_abdullah/`: SCAN, C-SCAN, priority/EDF/hybrid scheduling, worker/interrupt logic.
- `team_work/muhammad_bin_riaz/`: synchronization, starvation aging, buffer cache, process states, metrics/reporting.
- `cpp/src/main.cpp` and `gui/`: integration entry points. Coordinate changes to these files before merging.

## Important scope notes
This is an educational simulator, not a real hardware disk driver. One simulated disk operation is active at a time. Producer threads and the interrupt-handler thread demonstrate concurrency; a mutex protects shared queue access. The disk itself remains serialized.

The C++ core is the source of truth. The Python program only renders inputs/results. Build the C++ engine before starting the GUI.
