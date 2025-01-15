# 🎓 University Labs - Computer Science Projects

A comprehensive collection of laboratory work, assignments, and projects completed during my Bachelor's degree in Computer Science at NUST. This repository showcases hands-on implementations across multiple core CS disciplines, demonstrating practical applications of theoretical concepts.

[![GitHub](https://img.shields.io/badge/GitHub-Repository-blue?style=flat&logo=github)](https://github.com/Junaid7200/University-Labs)
[![License](https://img.shields.io/badge/License-MIT-green.svg)](LICENSE)

---

## 📚 Table of Contents

- [Overview](#overview)
- [Courses & Subjects](#courses--subjects)
  - [Data Structures](#data-structures)
  - [Operating Systems & Parallel Computing](#operating-systems--parallel-computing)
  - [Databases](#databases)
  - [Web Application Development](#web-application-development)
  - [Object-Oriented Programming](#object-oriented-programming)
  - [Assembly Language](#assembly-language)
- [Technologies Used](#technologies-used)
- [Repository Structure](#repository-structure)
- [Key Projects & Highlights](#key-projects--highlights)
- [Getting Started](#getting-started)
- [Contributing](#contributing)
- [License](#license)
- [Contact](#contact)

---

## 🔍 Overview

This repository contains **350+ commits** spanning multiple semesters of coursework, including:
- **Lab assignments** with detailed implementations
- **Evaluation projects** demonstrating mastery of concepts
- **Home tasks** for additional practice
- **Final projects** showcasing integration of multiple concepts

All code is organized by subject area and includes comprehensive implementations with documentation, comments, and sample outputs where applicable.

---

## 📖 Courses & Subjects

### Data Structures
**Location:** `Data_Structures/`

Comprehensive implementations of fundamental and advanced data structures with practical applications.

**Topics Covered:**
- **Linear Structures:** Arrays, Linked Lists (Singly, Doubly, Circular), Stacks, Queues (Circular, Priority)
- **Tree Structures:** Binary Trees, Binary Search Trees (BST), AVL Trees, B-Trees, Expression Trees
- **Heap Structures:** Min Heap, Max Heap, Heap Sort implementation
- **Recursion:** Factorial, Fibonacci, Tower of Hanoi, backtracking algorithms
- **Sorting & Searching:** QuickSort, MergeSort, HeapSort, Binary Search variants

**Key Implementations:**
- `BTree.cpp` - Complete B-Tree implementation with insertion, deletion, and traversal
- `MaxHeap_Array.cpp` - Array-based max heap with heapify operations
- `HeapSort.cpp` - Efficient heap sort algorithm
- Multiple lab evaluations demonstrating mastery of concepts

---

### Operating Systems & Parallel Computing
**Location:** `OS/`, `OS-PDC/`

Extensive work in systems programming, concurrent programming, and distributed computing paradigms.

**5th Semester - Operating Systems:**
- **Process Management:** Fork system calls, process creation hierarchies, exec family
- **Inter-Process Communication:** Pipes, shared memory, message queues
- **Multithreading:** POSIX threads (pthreads), thread synchronization
- **Synchronization Primitives:**
  - Mutex locks and condition variables
  - Semaphores (counting and binary)
  - Peterson's algorithm, Dekker's algorithm
  - Compare-and-swap, atomic operations
- **Classical Problems:**
  - Producer-Consumer with bounded buffer
  - Readers-Writers problem
  - Dining Philosophers problem
- **Concurrency Issues:** Race conditions, deadlock detection, livelock demonstration
- **Shell Programming:** Custom shell implementation with command parsing

**6th Semester - Parallel & Distributed Computing:**
- **Message Passing Interface (MPI):**
  - Point-to-point communication (blocking/non-blocking)
  - Collective operations (broadcast, scatter, gather, reduce)
  - Ring topology communication patterns
  - Laplace equation solver using domain decomposition
  - Performance analysis and timing measurements
- **OpenMP Parallel Programming:**
  - Parallel regions and work-sharing constructs
  - Data scope clauses (private, shared, firstprivate, lastprivate)
  - Atomic operations and critical sections
  - Loop parallelization with scheduling strategies
  - Parallel K-Means clustering implementation
  - Performance optimization with loop tiling and collapsing
- **Containerization:** Docker basics, multi-container applications

**Technologies:** C, C++, POSIX API, MPI (MPICH/OpenMPI), OpenMP, GCC, Docker, Linux/Unix

---

### Databases
**Location:** `Databases/`

Comprehensive database design, implementation, and querying across multiple DBMS platforms.

**Topics Covered:**
- **Relational Database Design:** ER diagrams, normalization (1NF, 2NF, 3NF, BCNF), schema design
- **SQL Programming:**
  - DDL: CREATE, ALTER, DROP operations
  - DML: INSERT, UPDATE, DELETE, SELECT queries
  - Complex joins (INNER, OUTER, CROSS, SELF)
  - Subqueries (correlated and non-correlated)
  - Aggregate functions and GROUP BY clauses
  - Window functions and CTEs
- **Database Management Systems:**
  - Microsoft Access (`.accdb` databases with forms and reports)
  - Microsoft SQL Server (T-SQL, stored procedures, triggers)
  - Oracle Database (PL/SQL programming)
- **Advanced Concepts:** Transactions, indexing, query optimization, database normalization

**Key Files:**
- `Lab 07&08 SQL Query.sql` - Complex query demonstrations
- `LAB12_DB.sql` - Comprehensive database operations
- Multiple Visio (`.vsdx`) ER diagram files
- Sample databases with realistic data models

---

### Web Application Development
**Location:** `Web/`

Full-stack web development projects covering front-end and back-end technologies.

**Topics Covered:**
- **HTML5 & CSS3:** Semantic markup, responsive design, CSS Grid, Flexbox, animations
- **JavaScript (ES6+):**
  - DOM manipulation and event handling
  - Asynchronous programming (Promises, async/await)
  - AJAX and Fetch API
  - Form validation and user interaction
- **Web Design Principles:** Accessibility, cross-browser compatibility, mobile-first design
- **Project Structure:** Organized activities and labs with progressive complexity

**Activities:**
- 6+ structured lab activities covering core web technologies
- Evaluation projects demonstrating integrated skills
- Practice exercises with JavaScript fundamentals

---

### Object-Oriented Programming
**Location:** `OOP/`

Database-focused OOP projects demonstrating data modeling and SQL integration.

**Content:**
- Object-relational mapping concepts
- Database workshop implementations
- SQL scripting for OOP paradigms
- Final evaluation projects

---

### Assembly Language
**Location:** `Assembly/Lab_Eval_asm/`

Low-level programming using Microsoft Macro Assembler (MASM) with Irvine32 library.

**Topics Covered:**
- **x86 Architecture:** Registers (EAX, EBX, ECX, EDX), flags, stack operations
- **Arithmetic Operations:** ADD, SUB, MUL, DIV, bitwise operations
- **Control Flow:** Conditional jumps, loops, procedures
- **Irvine32 Library:** Console I/O, graphics primitives, string operations
- **Project Structure:**
  - `AddSub2.asm` - Basic arithmetic operations
  - `ASM_Temp.asm` - Template file with boilerplate code
  - Visual Studio project configuration for MASM

**Development Environment:** Microsoft Visual Studio, MASM (ml.exe), Irvine32.lib

---

## 🛠️ Technologies Used

### Programming Languages
![C](https://img.shields.io/badge/C-00599C?style=flat&logo=c&logoColor=white)
![C++](https://img.shields.io/badge/C++-00599C?style=flat&logo=c%2B%2B&logoColor=white)
![Assembly](https://img.shields.io/badge/Assembly-654FF0?style=flat&logo=assemblyscript&logoColor=white)
![SQL](https://img.shields.io/badge/SQL-4479A1?style=flat&logo=postgresql&logoColor=white)
![JavaScript](https://img.shields.io/badge/JavaScript-F7DF1E?style=flat&logo=javascript&logoColor=black)
![HTML5](https://img.shields.io/badge/HTML5-E34F26?style=flat&logo=html5&logoColor=white)
![CSS3](https://img.shields.io/badge/CSS3-1572B6?style=flat&logo=css3&logoColor=white)

### Frameworks & Libraries
- **Parallel Computing:** MPI (Message Passing Interface), OpenMP
- **System Programming:** POSIX Threads (pthreads), POSIX API
- **Assembly:** Irvine32 Library, MASM
- **Database:** Microsoft Access, SQL Server, Oracle Database

### Tools & Environments
- **IDEs:** Visual Studio, Visual Studio Code, SQL Server Management Studio
- **Version Control:** Git, GitHub
- **Containerization:** Docker
- **Compilers:** GCC, G++, MSVC, MASM (ml.exe)
- **Platforms:** Windows, Linux/Unix

---

## 📁 Repository Structure

```
University-Labs/
│
├── Assembly/                   # x86 Assembly language projects (MASM)
│   └── Lab_Eval_asm/          # Lab evaluations with Irvine32
│
├── Data_Structures/            # Comprehensive DS implementations
│   ├── Trees/                 # BST, AVL, B-Trees
│   ├── Heaps/                 # Min/Max heaps, HeapSort
│   ├── Linked Lists/          # Singly, Doubly, Circular lists
│   ├── Stacks/                # Array and linked implementations
│   ├── Queues/                # Circular, Priority queues
│   ├── Recursion/             # Recursive algorithms
│   └── Activity*/             # Lab activities and evaluations
│
├── Databases/                  # Database design & SQL
│   ├── *.sql                  # SQL scripts (DDL, DML, queries)
│   ├── *.accdb                # Microsoft Access databases
│   ├── *.vsdx                 # ER diagrams (Visio)
│   └── oracle-sample-database/ # Oracle DB samples
│
├── OOP/                        # Object-Oriented Programming
│   ├── *.sql                  # Database-OOP integration
│   └── database for OOP workshop/
│
├── OS/                         # Operating Systems (5th semester)
│   ├── Lab-1/ to Lab-6/       # Process management, IPC, threads
│   └── Lab-Eval-1/            # Evaluation projects
│
├── OS-PDC/                     # OS & Parallel Computing (5th & 6th)
│   ├── 5th semester OS/       # Advanced OS concepts
│   │   ├── Labs/              # Threading, synchronization
│   │   ├── Mids-prep/         # Midterm preparation (algorithms)
│   │   ├── Project/           # Custom shell implementation
│   │   └── Docker-Part2/      # Container technologies
│   │
│   ├── 6th semester PDC/      # Parallel & Distributed Computing
│   │   ├── MPI/               # Message Passing Interface projects
│   │   └── OMP/               # OpenMP parallel programming
│   │
│   └── Fast-OS-Stuff/         # Additional OS exercises
│
├── Web/                        # Web application development
│   ├── 1167-Activity*/        # Lab activities (HTML, CSS, JS)
│   ├── Lab-Evaluation-*/      # Evaluation projects
│   └── Notes/                 # Course notes and references
│
├── .gitignore                 # Git ignore rules
└── README.md                  # This file
```

---

## 🌟 Key Projects & Highlights

### 1. **B-Tree Implementation** (`Data_Structures/B tree/BTree.cpp`)
Complete B-Tree data structure with insertion, deletion, search, and traversal operations. Demonstrates understanding of self-balancing tree structures used in databases and file systems.

### 2. **Custom Unix Shell** (`OS-PDC/5th semester OS/Project/shell`)
A fully functional command-line shell with:
- Command parsing and execution
- Built-in commands (cd, exit, history)
- I/O redirection and piping
- Background process management

### 3. **Parallel K-Means Clustering** (`OS-PDC/6th semester PDC/OMP/Assignment-1/`)
OpenMP-based parallel implementation of K-Means algorithm:
- Sequential baseline for comparison
- Parallel optimization with shared/private data clauses
- Performance analysis across different thread counts
- Speedup and efficiency metrics

### 4. **MPI Laplace Solver** (`OS-PDC/6th semester PDC/MPI/laplace_solver`)
Distributed computing solution for Laplace equation using domain decomposition:
- 2D grid partitioning across MPI processes
- Ghost cell exchange for boundary conditions
- Convergence detection with collective operations

### 5. **Producer-Consumer with Bounded Buffer** (`OS-PDC/5th semester OS/Mids-prep/PC_boundedBuffer`)
Classic synchronization problem implementation:
- Semaphore-based coordination
- Thread-safe buffer operations
- Demonstrates prevention of race conditions

### 6. **Comprehensive SQL Database** (`Databases/LAB12_DB.sql`)
Complete database with:
- Multi-table schema design
- Complex queries with joins and subqueries
- Stored procedures and triggers
- Transaction management

---

## 🚀 Getting Started

### Prerequisites

Depending on which part of the repository you want to explore:

**For Data Structures & OS/PDC (C/C++):**
```bash
# Linux/macOS
sudo apt-get install build-essential  # Ubuntu/Debian
brew install gcc                       # macOS

# Install MPI
sudo apt-get install mpich libmpich-dev

# Install OpenMP (usually included with GCC)
gcc --version  # Verify OpenMP support
```

**For Assembly:**
- Microsoft Visual Studio with MASM support
- Irvine32 library (included in repository)

**For Databases:**
- Microsoft Access 2016+ (for `.accdb` files)
- SQL Server Management Studio or Oracle SQL Developer
- Any SQL client (DBeaver, DataGrip, etc.)

**For Web:**
- Any modern web browser (Chrome, Firefox, Edge)
- Optional: Node.js for running local development servers

### Running Examples

**Compile and run a C++ Data Structure:**
```bash
cd Data_Structures/Heaps
g++ -o heapsort HeapSort.cpp
./heapsort
```

**Compile and run OS threading program:**
```bash
cd "OS-PDC/5th semester OS/Labs/Lab-5"
gcc -o race 4-race-condition.c -pthread
./race
```

**Compile and run MPI program:**
```bash
cd "OS-PDC/6th semester PDC/MPI"
mpicc -o hello hello_mpi.c
mpirun -np 4 ./hello
```

**Compile and run OpenMP program:**
```bash
cd "OS-PDC/6th semester PDC/OMP/Lab-2"
gcc -o private private.c -fopenmp
./private
```

**Open a web project:**
```bash
cd Web/1167-Activity1
# Open index.html in your browser
```

---

## 🤝 Contributing

This repository is primarily for academic archival purposes. However, if you spot any issues or have suggestions:

1. Fork the repository
2. Create a feature branch (`git checkout -b feature/improvement`)
3. Commit your changes (`git commit -m 'Add some improvement'`)
4. Push to the branch (`git push origin feature/improvement`)
5. Open a Pull Request

---

## 📄 License

This project is licensed under the MIT License - see the [LICENSE](LICENSE) file for details.

**Note:** This repository contains academic work completed as part of university coursework. While the code is open-source, please ensure you follow your institution's academic integrity policies if you're using this as a reference for your own coursework.

---

## 📧 Contact

**Junaid Ahmad**
- GitHub: [@Junaid7200](https://github.com/Junaid7200)
- LinkedIn: [Connect with me](https://linkedin.com/in/junaid-ahmad)
- Email: junaidahmad7200@gmail.com

---

## 🙏 Acknowledgments

- **NUST (National University of Sciences and Technology)** - For providing excellent education and learning opportunities
- **Course Instructors** - For their guidance and mentorship throughout these courses
- **Open Source Community** - For the tools and resources that made this learning journey possible

---

<div align="center">

### ⭐ If you find this repository helpful, please consider giving it a star!

**Made with ❤️ by Junaid Ahmad**

</div>
