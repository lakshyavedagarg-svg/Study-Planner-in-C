
# Study Planner

> Organize. Focus. Track.

A terminal-based Study Planner developed in C to help students organize academic tasks, prioritize their workload, manage study time, and monitor their progress.

## Overview

Managing assignments, examinations, and revision simultaneously can be challenging. Study Planner provides a simple command-line solution that combines task management, priority-based planning, and a Pomodoro-inspired focus timer in a single application.

Developed as a first-year university C Programming project, it also serves as a practical productivity tool for students.

## Features

- **Task Management** — Add, view, complete, and delete study tasks.
- **Priority-Based Planning** — Organize pending tasks by High, Medium, and Low priority.
- **Study Time Estimation** — Assign estimated study time to each task.
- **Focus Timer** — Study using predefined or custom countdown timers.
- **Dynamic Progress Bar** — Visual representation of timer and task completion progress.
- **Progress Dashboard** — View completed tasks, pending tasks, and estimated study workload.
- **Persistent Storage** — Save and restore task records using binary file handling.
- **Menu Validation** — Handle unsupported menu selections.

## Main Menu

```text
=========================================
             STUDY PLANNER
=========================================
1. Add Task
2. View All Tasks
3. Today's Study Plan
4. Mark Task Complete
5. Delete Task
6. Focus / Pomodoro Timer
7. Progress Dashboard
0. Exit
=========================================
```

## Focus Timer

The application provides four timer modes:

| Mode | Duration |
|------|----------|
| Pomodoro | 25 minutes |
| Short Focus | 10 minutes |
| Custom Timer | User-defined |
| Demo Mode | 10 seconds |

The countdown and progress bar update dynamically every second.

```text
Time Left: 17:53  [#####---------------]  28%
```

## Progress Dashboard

The dashboard displays task completion statistics and estimated study workload.

Example:

```text
Total Tasks          : 2
Completed Tasks      : 1
Pending Tasks        : 1

Task Progress        : [##########----------] 50%

Planned Study Time   : 200 minutes
Completed Study Work : 80 minutes
```

Completed study work represents the estimated duration of completed tasks rather than automatically recorded focus time.

## C Programming Concepts Used

| Concept | Implementation |
|---------|----------------|
| Structures | Store task information |
| Arrays | Manage multiple task records |
| Functions | Separate program operations |
| Pointers | Access structure members |
| Strings | Store subjects and task descriptions |
| Loops | Process tasks and countdown timers |
| Conditional Statements | Validate choices and task status |
| Switch-case | Control menu navigation |
| File Handling | Save and restore task records |
| Arithmetic Operations | Calculate progress percentages |

## Technologies Used

- C Programming Language
- Clang / GCC Compiler
- Visual Studio Code
- Command-Line Interface
- Binary File Handling

### Header Files

```c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
```

## Project Structure

```text
Study-Planner/
├── study_planner.c
├── README.md
├── .gitignore
└── tasks.dat
```

The `tasks.dat` file is automatically generated when tasks are saved.

## Getting Started

### Requirements

- C compiler (GCC or Clang)
- macOS or Linux terminal

### Compilation

```bash
clang study_planner.c -o study_planner
```

Alternatively, using GCC:

```bash
gcc study_planner.c -o study_planner
```

### Execution

```bash
./study_planner
```

Select an option from the main menu to start using the application.

## Data Storage

Task records are stored locally in `tasks.dat`.

The program uses:

- `fopen()` — Open the data file.
- `fwrite()` — Save task records.
- `fread()` — Load previously saved records.
- `fclose()` — Close the file.

Previously saved tasks are loaded when the application starts again.

## Current Limitations

- Supports a maximum of 100 tasks.
- Runs through a terminal-based interface.
- Study time is based on user-provided estimates.
- The focus timer blocks menu interaction until it finishes.
- The current timer implementation uses POSIX `sleep()`.

## Future Improvements

- Task editing
- Deadline management
- Automatic focus-session logging
- Subject-wise study statistics
- Pause and resume timer
- Improved input validation
- Weekly study reports

## Author

**Lakshya Garg**

B.Tech Computer Science and Engineering

Developed as a C Programming academic project.

---

**Organize better. Focus longer. Track your progress.**
