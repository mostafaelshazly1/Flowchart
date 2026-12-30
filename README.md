# Flowchart Designer & Simulator (CMPG102 - Fall 2025)

An object-oriented **C++ Flowchart Designer, Simulator, Debugger, and C++ Code Generator** built with the **CMUgraphicsLib** GUI library for **Cairo University — Faculty of Engineering (CMPG102: Programming Techniques)**.

---

## Overview

This desktop application allows users to visually design algorithmic flowcharts, connect statements with orthogonal directed arrows, validate their logic, simulate execution interactively, step through execution in a visual debugger, and export equivalent structured C++ source code without `goto` statements.

The application operates in two modes:
- **Design Mode**: Draw, edit, connect, select, copy, cut, paste, delete, save, and load flowcharts.
- **Simulation Mode**: Validate flowcharts, run them with interactive keyboard input and live output, debug step-by-step with a variable watch panel, and generate equivalent C++ code files.

---

## Features

### 1. Design Mode
- **9 Flowchart Statement Types** (all supporting `double` variables):
  - **Start** & **End** (Oval shapes)
  - **Declare & Initialize Variable** (Rectangle, e.g. `double x = 0`)
  - **Value Assignment** (Rectangle, e.g. `Age = 12.5`)
  - **Variable Assignment** (Rectangle, e.g. `X = Y`)
  - **Operator Assignment** (Rectangle, single arithmetic operator `+`, `-`, `*`, `/`, e.g. `discount = price * 0.02`)
  - **Conditional Statement** (Diamond, comparison operators `==`, `!=`, `>`, `<`, `>=`, `<=` with labeled **Y** / **N** branches for `if/else` and `while` loops)
  - **Read Statement** (Parallelogram, reads a validated `double` from the keyboard during simulation)
  - **Write Statement** (Parallelogram, prints a variable's value or a quoted string message like `"Enter a value"`)
- **Smart Orthogonal Connectors**:
  - Automatically routes connectors cleanly around shapes (downward Z-bends, right/left diamond branches, and upward loop-back channels) without crossing through statement blocks.
  - Strictly enforces **no free connectors** and branch limits (1 outgoing connector for normal statements, 2 for Condition statements: YES = 1, NO = 2).
- **Centered & Auto-Scaled Statement Text**:
  - Text inside every shape is measured and centered horizontally and vertically, automatically scaling down the font size for longer expressions so text stays neatly inside each block.
- **Full Editing & Clipboard Support**:
  - **Select / Unselect** (single-selection mode with red highlight for both statements and connectors)
  - **Edit Statement** (polymorphically edits any selected statement's parameters)
  - **Delete** (deleting a statement automatically deletes all its incoming/outgoing connectors)
  - **Copy / Cut / Paste** (deep-copy clipboard with proper memory deallocation and unlimited multiple pastes)
- **File Persistence**:
  - **Save Flowchart** and **Load Flowchart** using the standard project text file format (supports saving incomplete charts and clearing the canvas before loading).

### 2. Simulation Mode
- **Validate**:
  - Verifies exactly one `Start` and one `End` statement.
  - Verifies every statement has the required number of outgoing connectors.
  - Verifies full graph connectivity from `Start` and reachability of `End` (BFS).
  - Verifies every variable is declared and initialized before use along all execution paths.
- **Run**:
  - Automatically validates before executing.
  - Interactively prompts for keyboard input on `Read` statements and prints `Write` outputs live in the Output Bar.
  - Guards against division by zero and infinite loops.

### 3. Bonus Operations
- **Step-by-Step Debugger (`Debug`)**:
  - Highlights the current statement in red before each step and waits for user click to advance.
  - Displays a live **Variables Watch Table** alongside accumulated **Program Output** in the Output Bar after every step.
- **C++ Code Generator (`Generate C++ Code`)**:
  - Validates the flowchart and exports a clean, indented, compilable `.cpp` file.
  - Detects `if`, `if / else`, and `while` loop structures via control-flow graph analysis — **no `goto` statements** are emitted.

---

## Architecture & OOP Design

The project strictly follows the course's OOP class hierarchy and single-responsibility architecture:

- **`ApplicationManager`** (`ApplicationManager.h/.cpp`): The maestro class that owns `StatList`, `ConnList`, `pSelectedStat`, `pSelectedConn`, `pClipboard`, `pIn`, and `pOut`. Dispatches actions and updates the interface without leaking internal lists.
- **`GUI` (`Input`, `Output`, `UI_Info`)**: The **only** classes that directly interact with `CMUgraphicsLib`. All user input (mouse clicks, validated numbers/variables/operators) flows through `Input`, and all drawing/messages flow through `Output`.
- **`Statement` Hierarchy (`Statements/`)**: Abstract base class `Statement` with 9 concrete subclasses overriding virtual methods: `Draw`, `InSide`, `GetInlet`, `GetOutlet`, `SetPosition`, `Edit`, `Clone`, `Save`, `Load`, `ValidateVariables`, `Simulate`, and `GenerateCode`.
- **`Connector`** (`Connector.h/.cpp`): Encapsulates directed edges (`SrcStat`, `DstStat`, `OutletBranch`) with orthogonal hit-testing and serialization.
- **`Action` Hierarchy (`Actions/`)**: Every user operation has its own dedicated class inheriting from `Action` (`ReadActionParameters()` + `Execute()`).
- **`HelperFn`** (`HelperFn.h/.cpp`): Validation and operator-conversion utilities (`IsValue`, `IsVariable`, `ValueOrVariable`, `IsStringLiteral`, `ArithOpToStr`, `CompOpToStr`).

---

## Project Structure

```text
Phase2_Code_F25/
├── Actions/                 # All Design Mode, Simulation Mode, and Bonus Action classes
├── CMUgraphicsLib/          # Open-source graphics library & JPEG loader
├── GUI/                     # Input, Output, and UI_Info classes
├── Samples/                 # 3 ready-to-load sample flowchart files
│   ├── chart1_discount.txt  # if/else discount calculation (PDF Figure 3 example)
│   ├── chart2_sum_loop.txt  # while loop summing 1..n
│   └── chart3_max_of_two.txt# Read/Write with string literals & variable assignment
├── Statements/              # Abstract Statement base class + 9 concrete statements
├── images/                  # Toolbar icons (.jpg) for Design & Simulation modes
├── ApplicationManager.h/.cpp
├── Connector.h/.cpp
├── DEFS.h
├── HelperFn.h/.cpp
├── main.cpp
├── PT Project.sln
├── PT Project.vcxproj
└── PT Project.vcxproj.filters
```

---

## Flowchart File Format

```text
<Number_of_Statements>
STRT          <ID> <x> <y>
DECLARE       <ID> <x> <y> <VarName> <InitialValue>
VALUE_ASSIGN  <ID> <x> <y> <LHS> <Value>
VAR_ASSIGN    <ID> <x> <y> <LHS> <RHS>
OP_ASSIGN     <ID> <x> <y> <LHS> <RHS1> <ADD|SUB|MUL|DIV> <RHS2>
COND          <ID> <x> <y> <LHS> <EQL|NEQ|GRT|SML|GRT_EQL|SML_EQL> <RHS>
READ          <ID> <x> <y> <VarName>
WRITE         <ID> <x> <y> <VarName|"Message">
END           <ID> <x> <y>
<Number_of_Connectors>
<Source_ID>   <Target_ID> <Outlet_Branch>   # 0 = normal, 1 = YES, 2 = NO
```

---

## How to Build & Run

1. Open **`PT Project.sln`** in **Visual Studio** (configured for `Win32 / x86`).
2. Select **`Debug | Win32`** or **`Release | Win32`**.
3. Press **`F5`** (Start Debugging) or **`Ctrl + F5`** (Start Without Debugging).
4. To try a pre-built flowchart immediately, click the **Load** icon in Design Mode and type:
   - `Samples\chart1_discount.txt`
   - `Samples\chart2_sum_loop.txt`
   - `Samples\chart3_max_of_two.txt`
5. Switch to **Simulation Mode** to test **Validate**, **Run**, **Debug**, and **Generate C++ Code**.
