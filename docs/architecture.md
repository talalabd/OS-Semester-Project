# Architecture

```text
Python Tkinter GUI
      | workload text protocol (stdin)
      v
C++20 disk_engine executable
      |
      +-- Abdul: request generation / queue / FCFS / SSTF
      +-- Talal: SCAN / C-SCAN / Priority / EDF / Hybrid / worker + interrupts
      +-- Muhammad: mutex/semaphore / aging / cache / process states / metrics
      |
      v
Structured text result (stdout)
      |
      v
Python GUI tables and metrics
```

Python does not calculate scheduling order, seek distance, wait time, cache outcomes, or starvation policy. Those calculations belong to the C++ executable.
