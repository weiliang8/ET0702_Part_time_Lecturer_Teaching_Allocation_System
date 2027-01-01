Developed for **ET0702: Data Structures and Algorithms**, AY2021/2022 Semester 2, Singapore Polytechnic

# Part-Time Lecturer Teaching Allocation System

A C++ console program that assigns part-time lecturers to module time slots, based on their module choices, feedback rating and teaching quota

## Problem

A school has several modules, each needing a number of 2-hour time slots. Each part-time lecturer has a feedback rating, three module choices in order of preference, and a quota (the most slots they can teach). The program fills as many slots as it can while respecting everyone's choices and quota


## Data Structures

| Data structure | How it is used |
|---|---|
| **Singly linked list** | Stores all lecturers, modules and allocation results. It grows as the files are read, so there is no fixed limit on the number of records |
| **Vector** | Stores each lecturer's module choices, the lecturers assigned to each module, and the ranked lists of names and ratings used during allocation |
| **Class** | Defines the nodes of each linked list and the functions that work on them |
| **String** | Stores names and the text read from the files before it is checked and converted to numbers |

## Features

- Reads modules and lecturers from text files, so the data can be changed without editing the code
- Allocates slots in two rounds
- Gives priority to higher-rated lecturers when a module has more takers than slots
- Never assigns a lecturer more slots than their quota
- Checks the input files and shows which field is wrong
- Shows the unfilled slots for each module and the remaining quota for each lecturer

## How It Works

### Round 1: allocate by choice and rating

Modules are processed in the order they appear in the module file. For each module, the program:

1. Finds the lecturers who picked it as their 1st choice
2. Removes anyone who has already used up their quota
3. Gives one slot each to the remaining lecturers, highest rating first
4. If slots are still free, repeats with 2nd choices, then 3rd choices

### Round 2: fill the remaining slots

For each module that still has free slots, lecturers already teaching it can take **one more slot** each, highest rating first, if their quota allows

Any slots still unfilled are shown as the module's **Balance**

## Example

Using the sample files in this repository:

| Module | Code | Slots |
|---|---|---|
| Cloud Computing | C | 2 |
| Linux | L | 4 |
| Semiconductor | S | 3 |
| Robotics | R | 1 |
| Electric Vehicle | V | 4 |

| Lecturer | Rating | Choices (1st, 2nd, 3rd) | Quota |
|---|---|---|---|
| Hinny Kong | 4.3 | C, V, S | 3 |
| Jamie Liao | 3.7 | C, R, L | 4 |
| Hakim | 4.5 | C, V, R | 4 |
| Bruno Tan | 3.2 | V, S, R | 3 |
| Selva Kumar | 4.1 | R, C, L | 4 |

**Round 1:** three lecturers want Cloud Computing first, but it has only two slots. Hakim (4.5) and Hinny Kong (4.3) get them because they have the highest ratings. Four slots are left unfilled across Linux, Semiconductor and Electric Vehicle

![Round 1 output](images/round-1.png)

**Round 2:** lecturers with quota left take a second slot in those modules, and every slot is filled

![Round 2 output and remaining quotas](images/round-2.png)

### Linked List Classes

| Class | Stores |
|---|---|
| `ListLecturer` | Name, rating, module choices (`vector<char>`) and quota |
| `ListModule` | Module name, code and number of slots |
| `ListAllocated` | Module code and the lecturers assigned to it (`vector<string>`) |

### Algorithms

| Technique | How it is used |
|---|---|
| `sort` | Orders the ratings from highest to lowest |
| `find` | Looks up module codes and lecturer names in a vector |
| `count` | Counts the slots a lecturer already has, to check against their quota |
| `Linked list traversal` | Goes through each lecturer and module using pointers |
| Iterators | Step through the vectors, one choice or name at a time |

### Main Functions

| Function | Purpose |
|---|---|
| `ExtractData_Module`, `ExtractData_Lecturer` | Read and check the input files |
| `compare_modcode` | Check that every lecturer choice matches a module |
| `SortLecturername_ranked` | List all lecturers from highest to lowest rating |
| `SortLecturername_choicesranked` | Sort a module's candidates by rating |
| `StoreAllocated` | Save the Round 1 result for a module |
| `allocated_newlect` | Add the extra Round 2 slots |
| `output` | Print each round and the remaining quotas |

Both allocation rounds are in `main()`.

## Project Structure

```
Mini Project/
  Mini Project.sln               Visual Studio solution
  Mini Project/
    Mini Project_Final.cpp       Source code
    Module File.txt              Sample modules
    Lecturer Info File.txt       Sample lecturers
images/                          README screenshots
```

## Getting Started

### Requirements

- Windows
- Visual Studio 2019 or later with the **Desktop development with C++** workload

### Run the Program

1. Open `Mini Project/Mini Project.sln` in Visual Studio. If you use a newer version than 2019, accept the prompt to retarget the project
2. Press **Ctrl+F5** to build and run
3. Enter the two file names when asked:

   ```
   Enter Module File name with .txt extension: Module File.txt
   Enter Lecturer Info File name with .txt extension: Lecturer Info File.txt
   ```

## Input File Format

**Module file:** one module per line

```
Cloud Computing (C) : 2
Linux (L) : 4
```

![Sample module file](images/module-file.png)

**Lecturer file:** four lines per lecturer, in this order: name, rating, three module codes, quota

```
Hinny Kong
4.3
C V S
3
```

![Sample lecturer file](images/lecturer-info-file.png)

Rules for both files:

- Module codes must be a single capital letter
- Names must include a capital letter
- Slots and quota must be whole numbers
- Every lecturer must list three choices, and each must match a code in the module file
- Do not leave a blank line at the end of the file

Exception handling: If a file is missing or a value is invalid, the program shows an error and exit the program. For example:

```
Exception Error(s) found in "Lecturer Info File.txt" :
INVALID LECTURER RATING
```

##  Contribution

Built in a team of 3. I designed and wrote the **Round 1 allocation algorithm** in C++:

- Designed a greedy algorithm that assigns lecturers to modules based on their preferences, ratings, teaching quotas and the slots available
- Used linked lists, vectors and C++ standard library algorithms to store, rank and match the data