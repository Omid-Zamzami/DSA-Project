# Café for Everyone

**Iran University of Science and Technology (IUST)**  
**Data Structures and Algorithms (DSA) Final Project**  
**Semester 4051**

**Instructor:** Dr. Arman Sepehr

**Project designers:**
- Habibollah Panbechi
- Sadra Bakhshi
- Amirreza Khaleghverdi

---

## About

Sina and Amirhossein want to meet their friends at a café. Everyone starts from a different corner of the city. The group wants short routes, but nobody should walk much further than the others. When a person joins or leaves, or a street closes, the best café can change.

In this project you model the city as a weighted, undirected graph and build the data structures behind it yourself. You then pick the fairest meeting café with Dijkstra's algorithm and keep the answer up to date as the city changes.

## Learning Goals

- Implement a singly linked list (`DynamicList`) and a hash table (`HashTable`) without STL containers
- Represent a graph with adjacency lists
- Traverse a graph with DFS
- Compute shortest paths with Dijkstra's algorithm
- Cache results and invalidate them with versioning
- Manage dynamic memory correctly (ownership, destructors, no leaks)

## Project Structure

```text
.
├── CMakeLists.txt
└── src/
    ├── main.cpp
    ├── DynamicList.hpp
    ├── Graph.hpp
    ├── Graph.cpp
    ├── HashTable.hpp
    ├── HashTable.cpp
    └── Node.hpp
```

## Build and Run

Requires CMake 3.10+ and a C++17 compiler.

```bash
mkdir build
cd build
cmake ..
cmake --build .
cd ..
./build/meetup
```

The program reads from standard input and prints no prompts. 

If you add new `.cpp` files, list them in `add_executable(...)` in `CMakeLists.txt`.

## Input Format

```text
<node count> <edge count>
<node numbers>
<u> <v> <cost>        (one line per street)
<commands...>
```

The first café number on the second line is the start of the `test` traversal. All streets are open at the start.

## Commands

| Command | Description |
|---------|-------------|
| `test` | Print the DFS order from the first café |
| `join <node>` | Add a person starting at that café |
| `left <node>` | Remove one person who started at that café |
| `mode fair` | Score cafés by fairness only (default) |
| `mode weighted <a>` | Set the fairness weight `a` in `[0, 1]` |
| `update <u> <v> <cost>` | Change a street's length, keeping it open or closed |
| `close <u> <v>` | Temporarily close a street |
| `open <u> <v>` | Reopen a closed street |
| `add <u> <v> <cost>` | Add a new street |
| `remove <u> <v>` | Delete a street |
| `exit` | Stop the program |

Invalid commands are rejected without changing any state, and the error is written to `stderr`.

## Scoring

For a candidate café, let `dᵢ` be the shortest distance of person `i` and `n` the group size.

```text
FairScore(c)       = Σ_{i<j} |dᵢ − dⱼ| / (n(n−1)/2)
AverageDistance(c) = Σ dᵢ / n
Score(c)           = α · FairScore(c) + (1 − α) · AverageDistance(c)
```

A lower score is better. Only cafés reachable by everyone are compared, and all cafés tied for the lowest score are printed in ascending order. If the group is empty or no café is shared, print `None`.

## Example

**Input:**

```text
3 3
1 2 3
1 2 4
2 3 4
1 3 2
test
join 1
join 3
mode weighted 0.25
close 3 1
open 1 3
remove 3 1
add 1 3 2
update 3 1 8
left 3
mode fair
left 1
exit
```

**Expected output:**

```text
1 2 3
1 2 3
2
1 3
2
1 3
2
1 3
2
1
1 2 3
None
```

## Project Policies and Submission Guidelines

### 1. Academic Integrity

Copying code or project implementations from other students is strictly prohibited. Confirmed plagiarism will result in a zero for the entire project.

### 2. Use of AI Tools

AI tools may be used for learning, understanding concepts, and debugging guidance. However, using them to obtain direct answers or project code and submitting their output as your own work is prohibited.

If you use AI tools, you must document their use by providing the tool names and links to the relevant conversations.

You must fully understand your project and be able to explain its code, implementation logic, and design decisions.

### 3. Repository and Submission

The main project repository will be provided with a Starter Kit containing the initial files and project structure. Using the Starter Kit is optional.

Every student must fork the main repository and carry out their implementation in their own fork, even if they choose not to use the Starter Kit. The link to the personal repository must be included in the project submission.

Part of the project grade will be based on the commit history. Use regular, incremental commits with meaningful messages to document your development progress.

## Credits

- **Course:** Data Structures and Algorithms, Iran University of Science and Technology, semester 4051
- **Instructor:** Dr. Arman Sepehr
- **Designed by:** Habibollah Panbechi, Sadra Bakhshi, Amirreza Khaleghverdi