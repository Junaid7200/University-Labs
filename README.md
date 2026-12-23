# University Labs

Lab work, assignments, lab evaluations and small projects from my BSCS degree at National Textile University (NTU), Faisalabad. Each folder is one course. Most code is C, C++ or Python, with SQL, C#, Dart (Flutter), MATLAB, x86 assembly and web work in the other courses. Lab reports (`.docx`/`.pdf`) sit next to the code they describe.

## Courses

| Folder | Course | What is inside |
| --- | --- | --- |
| `Data_Structures/` | Data Structures (C++) | Arrays, singly, doubly and circular linked lists, static and dynamic stacks, array, linked, circular and priority queues and a deque, recursion exercises, BST, AVL and n-ary trees, a B-tree (`B tree/BTree.cpp`), min and max heaps (array and linked) and heap sort. |
| `OS/`, `OS-PDC/5th semester OS/` | Operating Systems (C, Linux) | Process creation with `fork`, POSIX threads, mutexes and semaphores, producer-consumer with a bounded buffer, Peterson's and Dekker's algorithms, lock variables, compare-and-swap and atomic operations, livelock and race condition demos, lab evaluations, and a small custom shell project (`Project/shell.c`, with `cd`, `exit` and output redirection, plus a Tkinter wrapper in `main.py`). |
| `OS-PDC/6th semester PDC/` | Parallel and Distributed Computing (C) | OpenMP labs (parallel for, private, firstprivate and lastprivate, critical, atomic, dynamic scheduling) and Assignment 1, K-Means clustering parallelized with OpenMP; MPI labs (hello world, blocking and non-blocking ring communication, a Laplace solver) and Assignment 2 tasks. |
| `OS-PDC/Fast-OS-Stuff/` | OS practice | Extra C tasks on processes and threads. |
| `AI Labs/` | Artificial Intelligence (Python) | Lab notebooks, BFS, DFS, greedy best-first and A* search with performance metrics, a lab evaluation, an Olivetti faces notebook, and a document denoiser and OCR dataset pipeline (PDF to images, augmentation). |
| `DAA Code/` | Design and Analysis of Algorithms (Python, C++) | Brute force and divide and conquer sorting; dynamic programming (Fibonacci, 0/1 knapsack, LCS, matrix chain multiplication); graphs (BFS, DFS, Dijkstra, Bellman-Ford, Prim, Kruskal) and a BST. |
| `Databases/` | Databases (SQL) | ER and EER diagrams (Visio), table design with constraints, DDL and DML, joins, subqueries and aggregation lab scripts, lab evaluations, and Oracle 21c and SQL Server lab material. |
| `DCN/` | Data Communication and Networking | Cisco Packet Tracer labs and activities, with command cheat sheets for VLANs on switches, router address pools and ACLs. |
| `Web/` | Web Application Development | Six lab activities and evaluations in HTML and CSS, the later ones using Tailwind CSS. |
| `OOP/` | Object-Oriented Programming (C#) | Lab and home task reports, final lab evaluation solutions in C#, and SQL scripts from the OOP database workshop. |
| `Assembly/` | Computer Organization and Assembly Language | x86 MASM labs with the Irvine32 library (`Lab_Eval_asm/` is a Visual Studio project) and lab reports. |
| `MAD/` | Mobile Application Development (Flutter, Dart) | Flutter lab projects (`lab_1`, `lab_11`, `lab_12`, `lab_13`, `lab_14`, practice) and lab reports. |
| `NC/` | Numerical Computing (MATLAB) | Lab tasks and assignments, divided differences, forward and backward differences. |

## Tech

C, C++, Python, C#, Dart and Flutter, SQL (SQL Server, Oracle), x86 assembly (MASM, Irvine32), MATLAB, HTML, CSS, Tailwind CSS, POSIX threads, OpenMP, MPI, Jupyter, Cisco Packet Tracer, Visual Studio, GCC.

## How to run

C and C++ (Linux, GCC):

```bash
g++ "Data_Structures/Heaps/HeapSort.cpp" -o heapsort && ./heapsort
gcc "OS-PDC/5th semester OS/Mids-prep/PC_boundedBuffer.c" -o pc -pthread && ./pc
gcc -fopenmp "OS-PDC/6th semester PDC/OMP/K-Means.c" -o kmeans && ./kmeans
mpicc "OS-PDC/6th semester PDC/MPI/hello_mpi.c" -o hello && mpirun -np 4 ./hello
```

- Python notebooks: open in Jupyter or VS Code.
- Flutter labs: run `flutter pub get` then `flutter run` inside a lab folder.
- Assembly: open `Assembly/Lab_Eval_asm/Assembly_MASM.sln` in Visual Studio with MASM enabled.
- SQL: run the scripts in SQL Server Management Studio or your SQL client.
- Packet Tracer labs (`.pkt`): open in Cisco Packet Tracer.

This is academic coursework. If you are a student, follow your own institution's academic integrity rules when using it as a reference.
