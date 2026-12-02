# Large-Scale Seating Arrangement Analyzer (C Language)

A modular, console-based C application that manages seating arrangements for large examinations, classrooms, and institutional events using **2D Arrays** and **Sparse Matrix (Triplet)** representations.

## Overview

In large examination halls, seats are naturally modeled as a 2D grid (rows × columns). When halls are partially occupied, many seats remain vacant (represented as `0`). This project demonstrates how **2D Arrays** manage seat layouts and how **Sparse Matrix** triplet representation `(row, col, value)` can compactly store only occupied seats and compare memory usage.

## Objectives

- Organize students across multiple examination rooms and seats.
- Prevent duplicate roll numbers and double-booking of seats.
- Provide fast linear search by roll number or student name.
- Analyze vacant seats, occupancy percentages, and room-wise utilization.
- Demonstrate **Sparse Matrix** conversion and compare matrix/triplet payload sizes.
- Persist student and seating data to text files (`data/students.txt` and `data/seating_data.txt`).

## Features

1. **Initialize Seating Arrangement** – Configure multiple rooms with custom rows and columns.
2. **Add Student Details** – Register students with roll number, name, branch, and semester.
3. **Display Registered Students** – View all students and their seat allocation status.
4. **Automatic Seating Allocation** – Assigns unallocated students to vacant seats room-by-room, row-by-row.
5. **Student Search** – Search by roll number or partial/full name (case-insensitive).
6. **Complete & Room-Wise Seating Display** – Tabular grid using `[X]` (occupied) and `[ ]` (vacant).
7. **Vacant Seat Analysis** – Room-wise and overall vacancy/occupancy percentages.
8. **Seating Statistics** – Total capacity, allocated/unallocated counts, and utilization.
9. **Sparse Matrix Representation** – Converts each room's 2D matrix into triplets and compares memory usage.
10. **File Management** – Save and load records between sessions.
11. **Input Validation** – Safe handling of invalid menu choices, non-numeric inputs, and capacity overflow.

## DSA Concepts Implemented

| DSA Concept | Application |
|---|---|
| **2D Array** | Fixed-size seat grids represent each room (`0` = vacant, `rollNumber` = occupied) |
| **Sparse Matrix (Triplet)** | Dynamically stores only occupied seats `(row, col, value)` and compares payload sizes |
| **Linear Search** | Searches student records by roll number or name |
| **Structures (`struct`)** | Models rooms, students, and sparse triplets |
| **Fixed-Capacity Storage** | Supports up to 20 rooms and 500 students, with up to 50 × 50 seats per room |
| **File Handling** | `fopen`, `fprintf`, `fgets`, `strtol`, `fclose` for persistence |

## Project Folder Structure

```
Large_Scale_Seating_Analyzer/
|-- main.c
|-- display_menu.c
|-- initialize_seating.c
|-- student_management.c
|-- seating_allocation.c
|-- seat_search.c
|-- calculate_statistics.c
|-- sparse_matrix.c
|-- display_arrangement.c
|-- vacant_seat_analysis.c
|-- file_management.c
|-- input_validation.c
|-- README.md
|-- data/
|   |-- students.txt
|   |-- seating_data.txt
|-- screenshots/
|-- documentation/
    |-- project_report.txt
    |-- viva_questions.txt
```

*(Note: No `.h` header files are used, per project specification.)*

## Compilation & Execution (Windows / GCC)

### Compile
```bash
gcc -Wall -Wextra -std=c99 main.c display_menu.c initialize_seating.c student_management.c seating_allocation.c seat_search.c calculate_statistics.c sparse_matrix.c display_arrangement.c vacant_seat_analysis.c file_management.c input_validation.c -o seating_analyzer.exe
```

### Run
```bash
.\seating_analyzer.exe
```

## Limitations

- Uses linear search ($O(n)$), which is simple and effective for college-scale datasets but slower for millions of records.
- Uses fixed-size arrays, so the room and student limits cannot be increased at runtime.
- Automatic allocation fills seats sequentially without branch-mixing or anti-cheating spacing rules.

## Future Improvements

- Add sorting by roll number and binary search ($O(\log n)$).
- Add branch-alternating seating allocation for exam invigilation.
- Export seating charts to CSV/HTML reports.
