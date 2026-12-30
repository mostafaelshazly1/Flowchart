<div align="center">

# 🔀 Flowchart Designer & Simulator

**A Full-Featured Object-Oriented C++ Flowchart IDE, Visual Debugger & C++ Code Generator**

[![Language](https://img.shields.io/badge/Language-C%2B%2B-00599C?style=for-the-badge&logo=cplusplus&logoColor=white)](https://isocpp.org/)
[![IDE](https://img.shields.io/badge/IDE-Visual%20Studio-5C2D91?style=for-the-badge&logo=visualstudio&logoColor=white)](https://visualstudio.microsoft.com/)
[![GUI](https://img.shields.io/badge/GUI-CMUgraphicsLib-2563EB?style=for-the-badge)](#)
[![Paradigm](https://img.shields.io/badge/Paradigm-OOP%20%7C%20Polymorphism-10B981?style=for-the-badge)](#)
[![Course](https://img.shields.io/badge/Cairo%20University-CMPG102-F59E0B?style=for-the-badge)](#)

*Draw flowcharts visually, validate your logic, run & debug step-by-step, and export clean structured C++ code — all inside one desktop app.*

[✨ Features](#-features) • [🎨 Modes](#-two-modes-of-operation) • [🧠 Architecture](#-oop-architecture) • [📄 File Format](#-flowchart-file-format) • [🚀 Getting Started](#-getting-started) • [🧪 Samples](#-ready-to-run-samples)

</div>

---

## 🌟 About The Project

**Flowchart Designer & Simulator** is an interactive desktop application built in **C++** using **Object-Oriented Programming** and **CMUgraphicsLib** for **Cairo University — Faculty of Engineering (CMPG102: Programming Techniques)**.

Instead of just sketching static boxes, this application lets you **build, validate, execute, visually debug, and compile flowcharts into real C++ code** — with zero `goto` statements!

---

## ✨ Features

### 🎨 Design Mode
Everything you need to build clean, readable flowcharts:

| Category | Capabilities |
| :--- | :--- |
| 🟦 **9 Statement Blocks** | `Start`, `End`, `Declare`, `Value Assign`, `Variable Assign`, `Operator Assign`, `Condition`, `Read`, `Write` |
| ➡️ **Smart Orthogonal Arrows** | Auto-routes connectors cleanly around shapes (Z-bends, right/left diamond branches `Y`/`N`, and upward loop channels) — **never cuts through blocks** |
| 🔤 **Auto-Centered Text** | Pixel-accurate centering inside every shape with automatic font scaling for long expressions |
| 🖱️ **Interactive Editing** | Single-selection highlight, polymorphic **Edit**, **Delete** (auto-cleans all connected arrows), **Copy**, **Cut**, and unlimited **Paste** |
| 💾 **Save & Load** | Full text-file persistence (even for incomplete charts) with clean canvas reload |
| 🛡️ **Input Validation** | Strict validation on variable names, `double` values, arithmetic (`+ - * /`), and comparison (`== != > < >= <=`) operators |

---

### ▶️ Simulation Mode & 🏆 Bonus Features

- ✅ **Smart Validator (`Validate`)**:
  - Ensures **exactly one `Start`** and **exactly one `End`** statement.
  - Verifies outgoing connector counts (`Condition` = 2 branches, `End` = 0, all others = 1).
  - Runs **BFS graph traversal** to guarantee full connectivity and reachability of `End`.
  - Tracks **variable declaration & initialization** along every execution path before any read, write, assignment, or condition uses them.
- ⚡ **Interactive Simulator (`Run`)**:
  - Automatically validates before execution.
  - Prompts for keyboard input on `Read` statements and renders `Write` results (variables or `"quoted messages"`) live in the **Output Bar**.
  - Built-in runtime protection against **division by zero** and **infinite loops**.
- 🐞 **[BONUS] Step-by-Step Visual Debugger (`Debug`)**:
  - Highlights the active statement in **red** at every step and waits for your click to step forward.
  - Displays a live **Variables Watch Table** alongside accumulated **Program Output** in the Output Bar.
- 💻 **[BONUS] Structured C++ Code Generator (`Generate C++ Code`)**:
  - Converts your validated flowchart into a clean, indented, compilable `.cpp` file.
  - Uses control-flow graph analysis to emit real **`if` / `if-else`** and **`while`** loops — **no `goto` statements!**

---

## 🧩 Supported Statements

| Shape | Statement | Example | Notes |
| :---: | :--- | :--- | :--- |
| ⭕ Oval | **Start / End** | `Start` / `End` | Entry & exit points of the flowchart |
| ▭ Rectangle | **Declare** | `double price = 0` | Declares & initializes a `double` variable |
| ▭ Rectangle | **Value Assign** | `Age = 12.5` | Assigns a constant `double` to a variable |
| ▭ Rectangle | **Var Assign** | `X = Y` | Assigns one variable's value to another |
| ▭ Rectangle | **Operator Assign** | `discount = price * 0.02` | Supports `+`, `-`, `*`, `/` |
| ◇ Diamond | **Condition** | `price > 10000` | Supports `==`, `!=`, `>`, `<`, `>=`, `<=` with **Y** (Right) & **N** (Left) branches |
| ▱ Parallelogram | **Read** | `Read price` | Reads a validated `double` from the keyboard |
| ▱ Parallelogram | **Write** | `Write "Sum:"` / `Write sum` | Prints a variable's value or a quoted message |

---

## 🧠 OOP Architecture

Built strictly around clean Object-Oriented principles — **Encapsulation, Inheritance, Polymorphism, and Single Responsibility**:

```mermaid
classDiagram
    ApplicationManager --> Input : pIn
    ApplicationManager --> Output : pOut
    ApplicationManager o-- Statement : StatList[]
    ApplicationManager o-- Connector : ConnList[]
    ApplicationManager ..> Action : creates & executes
    Action --> ApplicationManager : pManager
    Connector --> Statement : SrcStat / DstStat
    Statement <|-- Start
    Statement <|-- End
    Statement <|-- Declaration
    Statement <|-- ValueAssign
    Statement <|-- VarAssign
    Statement <|-- OprAssign
    Statement <|-- Condition
    Statement <|-- Read
    Statement <|-- Write
```

- 🎼 **`ApplicationManager`**: The maestro that manages `StatList`, `ConnList`, selection, and clipboard — delegates logic to actions and statements without breaking encapsulation.
- 🖥️ **`Input` & `Output` (`GUI/`)**: The *only* classes that talk directly to `CMUgraphicsLib`.
- 🧱 **`Statement` (`Statements/`)**: Abstract base class with virtual `Draw`, `InSide`, `Edit`, `Clone`, `Save`, `Load`, `ValidateVariables`, `Simulate`, and `GenerateCode`.
- ⚙️ **`Action` (`Actions/`)**: Every toolbar button has its own dedicated `Action` subclass (`ReadActionParameters()` + `Execute()`).

---

## 📂 Project Structure

```text
📁 Phase2_Code_F25
├── 📁 Actions/                 # 24 dedicated Action classes (Design, Simulation & Bonus)
├── 📁 Statements/              # Abstract Statement base class + 9 concrete statement types
├── 📁 GUI/                     # Input, Output, and UI_Info classes
├── 📁 CMUgraphicsLib/          # Graphics library & JPEG loader
├── 📁 images/                  # Toolbar icons (.jpg) for Design & Simulation modes
├── 📁 Samples/                 # 3 ready-to-load sample flowcharts
│   ├── 📄 chart1_discount.txt
│   ├── 📄 chart2_sum_loop.txt
│   └── 📄 chart3_max_of_two.txt
├── 📄 ApplicationManager.h/.cpp
├── 📄 Connector.h/.cpp
├── 📄 HelperFn.h/.cpp
├── 📄 DEFS.h
├── 📄 main.cpp
└── 📄 PT Project.sln
```

---

## 📄 Flowchart File Format

Saved `.txt` files follow a clean, human-readable format:

```text
9
STRT         1  200  70
DECLARE      2  200  135  price     0
DECLARE      3  200  200  discount  0
READ         4  200  265  price
COND         5  200  330  price     GRT   10000
OP_ASSIGN    6  420  400  discount  price MUL   0.02
OP_ASSIGN    7  30   400  discount  price MUL   0.01
WRITE        8  200  470  discount
END          9  200  530
9
1 2 0
2 3 0
3 4 0
4 5 0
5 6 1
5 7 2
6 8 0
7 8 0
8 9 0
```

### ⚡ Generated C++ Output Example

Running **Generate C++ Code** on the flowchart above automatically produces:

```cpp
#include <iostream>
using namespace std;

int main()
{
    double price = 0;
    double discount = 0;
    cin >> price;
    if (price > 10000)
    {
        discount = price * 0.02;
    }
    else
    {
        discount = price * 0.01;
    }
    cout << discount << endl;
    return 0;
}
```

---

## 🚀 Getting Started

### Prerequisites
- **Windows** with **Microsoft Visual Studio** (Desktop development with C++ workload).

### Build & Run
1. Clone the repository:
   ```bash
   git clone https://github.com/mostafaelshazly1/Flowchart.git
   cd Flowchart
   ```
2. Open **`PT Project.sln`** in Visual Studio.
3. Select **`Debug | Win32`** (x86) or **`Release | Win32`**.
4. Press **`F5`** (or **`Ctrl + F5`**) to build and launch the application!

---

## 🧪 Ready-to-Run Samples

Click the **Load** icon in Design Mode and type any of these paths to test immediately:

| File | Description |
| :--- | :--- |
| `Samples\chart1_discount.txt` | 💰 Calculates a discount using an `if / else` branch (`price > 10000`) |
| `Samples\chart2_sum_loop.txt` | 🔁 Reads `n` and computes `1 + 2 + ... + n` using a `while` loop |
| `Samples\chart3_max_of_two.txt` | ⚖️ Reads `a` and `b`, finds the maximum using `VarAssign`, and prints a message + result |

---

<div align="center">

Made with ❤️ in C++ for **CMPG102 — Cairo University, Faculty of Engineering**

</div>
