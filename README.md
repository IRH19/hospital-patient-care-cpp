# 🏥 Hospital Patient Care System

![C++](https://img.shields.io/badge/C++-11-00599C?style=flat-square) ![Data structures](https://img.shields.io/badge/Focus-Data_structures-7C3AED?style=flat-square)

A console app that runs four hospital desks, each on the data structure that suits its job. Every structure is **written from scratch**, without STL containers.

## Why each structure was chosen

| Desk | Data structure | Why it fits |
|:--|:--|:--|
| **Patient admission** | Circular queue | Patients are seen in the order they arrive |
| **Medical supplies** | Stack | The last supply added is the first one used |
| **Emergency department** | Priority queue (binary heap) | Critical cases go first, in `O(log n)` time |
| **Ambulance dispatch** | Circular queue with rotation | Shifts are shared fairly between ambulances |

All four live in [DataStructures.h](src/DataStructures.h). Records are saved to CSV files, so they're still there the next time you open the app.

## Build and run

You need CMake and a C++11 compiler.

```bash
cmake -B build
cmake --build build
./build/HospitalSystem
```

Or compile it directly:

```bash
g++ -std=c++11 src/*.cpp -o HospitalSystem
```

---

<sub>University group project for a Data Structures module. I was the team lead.</sub>
