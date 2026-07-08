# Personal Study Planner App (C++)

A comprehensive, object-oriented C++ console-based application engineered to help students organize, track, and balance their academic workloads. The program allows multiple users to register independently, track their respective subjects, monitor completed hours against target goals, and utilize polymorphic scheduling strategies to optimize exam preparation and daily study habits.

---

## 🚀 Core Features

### 👤 1. Robust Multi-User Authentication
- **Isolated Registration & Login System:** Supports data segregation for multiple users. Data paths are created dynamically based on credentials.
- **Persistent Secure Storage:** User accounts are stored structurally inside `users.txt`. Access is strictly prohibited unless correct credentials match.
- **Modular Design:** Driven by specialized `User` data profiles and an `AuthSystem` controller module.

### 📅 2. Comprehensive Study Planner Architecture
- **Complete CRUD Lifecycle:** Allows logged-in users to **Create (Add)**, **Read (Track)**, **Update (Progress Sessions)**, and **Delete (Drop)** subject blocks.
- **Progress Metrics:** Intuitively tracks pending vs. completed study hours while displaying a dynamic visual status indicator (`Pending` or `Completed`).
- **Data Persistence:** Automatically serializes user planner data to custom flat files (`planner_[RollNumber].txt`) upon every modification and reconstructs the data pipeline instantly at startup.

### ⚡ 3. Polymorphic Workload Balancers
Leverages object-oriented polymorphism to toggle between two distinct schedule generation tracks dynamically:
- **Balanced Daily Strategy:** Computes exact fractional daily study allocations by factoring in remaining hours over total days to the deadline.
- **Critical Exam Sprint Strategy:** Scans tasks for urgent high-priority thresholds (deadlines $\le$ 5 days) and isolates them under flagged visual warnings with accelerated study intensity algorithms.

### 💻 4. High-Fidelity Console Flow (UX)
- Features native runtime macro inspections to clear terminal screens seamlessly across operating systems (`CLS` for Windows and `CLEAR` for POSIX systems).
- Explicit validation confirmation windows with modular interactive menus that guide the user cleanly back to their primary control dashboard.

---

## 🛠️ Object-Oriented Design & Principles

The codebase relies strictly on robust, human-readable modular layouts split into logical Object-Oriented layers:

* **Encapsulation:** Data models (`User`, `Subject`) encapsulate internal attributes securely, interacting strictly via explicit parameter initialization.
* **Inheritance:** An abstract base class `Planner` encapsulates universal data handling operations (file parsing, array additions, removals). It is explicitly extended by specialized children: `DailyPlanner` and `ExamPlanner`.
* **Polymorphic Interfaces:** The scheduling kernel runs dynamically via `virtual void generateSchedule() = 0;`. Strategy objects swap out inside runtime pointer allocations seamlessly based on the user's specific workflow tracking selection.

---

## 📦 File Layout Structure

The planner maintains complete persistent records directly within its root folder:
* `users.txt`: Central register containing comma-delimited user entries (`Username,RollNumber,Password`).
* `planner_[RollNumber].txt`: Dynamic isolated data blocks built specifically for each registered user profile, containing specialized maps of saved courses.

---

## 🛠️ Compilation & Execution Guide

### Prerequisites
- A modern C++ compiler supporting the standard library components (`C++11` or higher recommended, such as GCC, Clang, or MSVC).

### Step-by-Step Execution

1. **Clone or Save the Script:**
   Save the application file onto your local filesystem as `main.cpp`.

2. **Compile the Source Code via Terminal:**
   ```bash
   g++ -std=c++11 main.cpp -o StudyPlanner
###  2. Comprehensive Study Planner Architecture
- **Complete CRUD Lifecycle:** Allows logged-in users to **Create (Add)**, **Read (Track)**, **Update (Progress Sessions)**, and **Delete (Drop)** subject blocks.
- **Progress Metrics:** Intuitively tracks pending vs. completed study hours while displaying a dynamic visual status indicator (`Pending` or `Completed`).
- **Data Persistence:** Automatically serializes user planner data to custom flat files (`planner_RollNumber.txt`) upon every modification and reconstructs the data pipeline instantly at startup.

###  3. Polymorphic Workload Balancers
Leverages object-oriented polymorphism to toggle between two distinct schedule generation tracks dynamically:
- **Balanced Daily Strategy:** Computes exact fractional daily study allocations by factoring in remaining hours over total days to the deadline.
- **Critical Exam Sprint Strategy:** Scans tasks for urgent high-priority thresholds (deadlines $\le$ 5 days) and isolates them under flagged visual warnings with accelerated study intensity algorithms.

###  4. High-Fidelity Console Flow (UX)
- Features native runtime macro inspections to clear terminal screens seamlessly across operating systems (`CLS` for Windows and `CLEAR` for POSIX systems).
- Explicit validation confirmation windows with modular interactive menus that guide the user cleanly back to their primary control dashboard.

---

##  Object-Oriented Design & Principles

The codebase relies strictly on robust, human-readable modular layouts split into logical Object-Oriented layers:

* **Encapsulation:** Data models (`User`, `Subject`) encapsulate internal attributes securely, interacting strictly via explicit parameter initialization.
* **Inheritance:** An abstract base class `Planner` encapsulates universal data handling operations (file parsing, array additions, removals). It is explicitly extended by specialized children: `DailyPlanner` and `ExamPlanner`.
* **Polymorphic Interfaces:** The scheduling kernel runs dynamically via `virtual void generateSchedule() = 0;`. Strategy objects swap out inside runtime pointer allocations seamlessly based on the user's specific workflow tracking selection.

---

##  File Layout Structure

The planner maintains complete persistent records directly within its root folder:
* `users.txt`: Central register containing comma-delimited user entries (`Username,RollNumber,Password`).
* `planner_RollNumber.txt`: Dynamic isolated data blocks built specifically for each registered user profile, containing specialized maps of saved courses.

---

##  Compilation & Execution Guide

### Prerequisites
- A modern C++ compiler supporting the standard library components (`C++11` or higher recommended, such as GCC, Clang, or MSVC).

### Step-by-Step Execution

1. **Clone or Save the Script:**
   Save the application file onto your local filesystem as `main.cpp`.

2. **Compile the Source Code via Terminal:**
   ```bash
   g++ -std=c++11 main.cpp -o StudyPlanner

3. **Launch the Executable Application:**
   * Windows:
     ```bash
     StudyPlanner.exe
   * Linux/macOS:
     ```bash
     ./StudyPlanner
