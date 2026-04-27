# Advanced Project Management System in C++ (Polymorphism & Exceptions)

## Overview

This project extends a project management system using advanced C++ concepts, including polymorphism, inheritance, and custom exception handling. It models real-world project workflows with multiple task types and project categories.

---

## Features

* Multiple project types (SoftwareProject, ResearchProject)
* Specialized task types (Development, Testing, Documentation)
* Task assignment across projects
* Custom exception handling for robust error management
* Budget tracking for projects

---

## System Design

### Core Components

#### Base Classes

* **Project** → base class for all projects
* **Task (abstract)** → base class for all task types
* **BaseTeamMember** → represents system users

#### Derived Classes

* **DevelopmentTask / TestingTask / DocumentationTask**
* **SoftwareProject / ResearchProject**
* **Budgeted (abstract)** → adds financial tracking

---

## Advanced Concepts Used

* **Polymorphism** (virtual functions, method overriding)
* **Multiple inheritance** (Project + Budgeted)
* **Abstract classes and interfaces**
* **Deep copying using virtual clone()**
* **Custom exception classes**

  * InvalidProjectException
  * TaskNotFoundException
  * MemberNotFoundException
  * AssignmentException

---

## Functionality

* Assign tasks with validation and constraints
* Handle invalid operations using exceptions
* Track tasks across multiple projects
* Display system state using polymorphism

---

## Example Scenarios

* Assigning tasks to team members
* Handling invalid project/task/member IDs
* Enforcing capacity limits
* Managing different project types with budgets

---

## How to Run

1. Compile the program

```bash
g++ assignment3.cpp -o advanced_manager
```

2. Run

```bash
./advanced_manager
```

---

## Key Takeaways

* Designed a modular and extensible system using advanced OOP
* Applied exception handling for robust program behavior
* Demonstrated real-world system architecture in C++

---

## Notes

This project was completed as part of a C++ course and is presented here as a portfolio project highlighting advanced object-oriented design.
