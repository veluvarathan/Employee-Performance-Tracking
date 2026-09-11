# Employee & Manager Management System (C++)

A lightweight, object-oriented Employee Management System written in modern C++. The application supports dynamic memory management, inheritance, dynamic polymorphism, class templates, and file persistence for managing employee and manager records via an interactive CLI interface.

---

## Key Features

* **Object-Oriented Design:** Uses inheritance with a base `Employee` class and a derived `Manager` class.
* **Smart Memory Management:** Utilizes `std::shared_ptr` to manage dynamic memory allocation safely without memory leaks.
* **CRUD Operations:**
  * **Create:** Add single or multiple Employees and Managers.
  * **Read:** Display all staff details or search specifically by ID.
  * **Update:** Modify existing record details by Employee ID.
  * **Delete:** Remove employee records permanently from the vector.
* **Performance Tracker:** Generates system-wide average performance scores using C++ Templates (`PerformanceTracker<T>`).
* **Bonus Calculation:** Computes performance-based monetary bonuses for staff members.
* **File Persistence:** Exports records into formatted table structures (`employees.txt`) and loads them back during system boot.

---

## Project Structure & Architecture

| Component | Description |
| :--- | :--- |
| **`Employee`** | Base class containing core member data (ID, Name, Position, Department, Salary, Performance Score). |
| **`Manager`** | Derived class inheriting from `Employee` with additional fields (`teamSize`, `budget`). |
| **`PerformanceTracker<T>`** | Template class capable of tracking performance metrics across different object types. |
| **`calculateBonus`** | Friend function accessing private salary and performance metrics to evaluate total bonus. |

---

## Getting Started

### Prerequisites

* Any standard C++ compiler with **C++11** or higher support (e.g., `g++`, `clang++`, or MSVC).

### Compilation & Execution

1. **Clone or download the project files.**

2. **Compile using `g++`:**
   ```bash
   g++ -std=c++11 main.cpp -o EmployeeManager
