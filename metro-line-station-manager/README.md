# Metro Line Station Manager Using Doubly Linked List

**Q5 | CO3 | L5 | SDG 11 – Sustainable Cities and Communities**

---

## 1. Project Title

**Metro Line Station Manager Using Doubly Linked List and Circular Doubly Linked List**

## 2. Course Outcome, Bloom's Level & SDG Alignment

- **Question:** Q5. Metro Line Station Manager
- **Course Outcome:** CO3
- **Bloom's Taxonomy Level:** L5 (Evaluate)
- **SDG Alignment:** SDG 11 – Sustainable Cities and Communities

## 3. Introduction

Urban metro rail systems must support **bidirectional train travel**, allowing trains to move smoothly from the starting terminal to the ending terminal and back. As cities grow, new stations are inserted along existing corridors and stations undergoing structural repairs are either temporarily marked closed or removed from the active route.

This project models a bidirectional metro line in **C (C11)** using a **Doubly Linked List (DLL)** with dynamic memory allocation (`malloc`/`free`). It also models a continuous loop/ring metro line using a **Circular Doubly Linked List (CDLL)** and evaluates why bidirectional linked structures are better suited for transit networks than a singly linked list.

## 4. Problem Statement

> "A metro line must allow trains to run in both directions. New stations are added and temporarily closed stations are removed during maintenance.
>
> (a) Model the line as a doubly linked list and define the node structure.
>
> (b) Write functions to insert a new station after a given station and to delete a closed station.
>
> (c) Convert the design to a circular doubly linked list for a ring line and evaluate the benefit.
>
> (d) Justify why a doubly linked list is better than a singly linked list here."

## 5. Objectives

- Model a bidirectional metro corridor using a dynamically allocated **Doubly Linked List**.
- Implement core operations: creation, insertion at beginning/end, insertion after a specified station, deletion, search (by ID and name), forward traversal, backward traversal, counting, and cleanup.
- Distinguish clearly between **temporary maintenance closure** (`isOpen = 0`, node retained) and **permanent station removal** (unlinking pointers and calling `free()`).
- Convert the design into a **Circular Doubly Linked List** to model a ring metro line where trains loop continuously in both directions.
- Enforce robust validation for duplicate IDs/names, empty names, invalid IDs, empty/single-node lists, nonexistent targets, and invalid menu inputs.
- Justify and compare Doubly Linked List vs Singly Linked List for bidirectional metro operations.

## 6. Technologies Used

- **Programming Language:** C
- **Standard:** C11
- **Data Structures:** Doubly Linked List (Linear) & Circular Doubly Linked List (Ring)
- **Compiler:** GCC (verified with `gcc -Wall -Wextra -pedantic -std=c11`, zero warnings)
- **IDE:** Visual Studio Code
- **Operating System:** Windows & Linux compatible (standard C11 headers only, no external libraries)

## 7. Doubly Linked List Explanation

In a **Doubly Linked List**, every station node stores two links:

- `prev`: points to the previous station (toward the starting terminal); `NULL` at the first station (`head`).
- `next`: points to the next station (toward the ending terminal); `NULL` at the last station (`tail`).

```text
NULL <- [101: Central Station] <-> [102: City Market] <-> [103: Railway Station] -> NULL
         ^                                                  ^
         head                                               tail
```

Both `head` and `tail` pointers are maintained so trains can start moving forward from `head` or backward from `tail` immediately in O(1) setup time.

## 8. Circular Doubly Linked List Explanation

In a **Circular Doubly Linked List**, there are no `NULL` links at the ends of the route:

- The first node's `prev` pointer points to the last node.
- The last node's `next` pointer points to the first node.
- For a single-node circular list, `node->prev == node` and `node->next == node`.

```text
   +---------------------------------------------------------------+
   v                                                               |
[201: Station A] <-> [202: Station B] <-> [203: Station C] <-> [204: Station D]
   ^                                                               |
   +---------------------------------------------------------------+
```

Every traversal uses a `do { ... } while (curr != head);` loop so that each station is visited **once** without causing an infinite loop.

**Benefit over Linear DLL:** A linear DLL terminates at `NULL`, requiring a train to stop and reverse direction. A circular DLL naturally models city loop/belt lines where trains operate continuously in clockwise or anti-clockwise directions.

## 9. Node Structure

Both the linear and circular implementations reuse the exact same `Station` structure defined in `src/doubly_linked_list.h`:

```c
typedef struct Station {
    int stationId;
    char stationName[100];
    int isOpen;
    struct Station *prev;
    struct Station *next;
} Station;
```

- `stationId`: Positive unique integer identifier (default linear stations use `101`–`107`; default circular ring uses `201`–`204`).
- `stationName`: Trimmed, non-empty, case-insensitively unique station name (up to 99 characters).
- `isOpen`: `1` (`STATION_OPEN`) for `OPEN`, `0` (`STATION_CLOSED`) for `CLOSED (Under Maintenance)`.
- `prev`: Pointer to the previous station node.
- `next`: Pointer to the next station node.

## 10. Operations and Their Working

### Linear Doubly Linked List (`src/doubly_linked_list.c`)

1. `createStation()` – Allocates a `Station` node dynamically with `malloc()`, checks for allocation failure, validates ID/name, and sets `prev = next = NULL`.
2. `insertAtBeginning()` – Inserts a new station before `head`, updates `oldHead->prev`, `newNode->next`, and `head`.
3. `insertAtEnd()` – Appends a new station after `tail`, updates `oldTail->next`, `newNode->prev`, and `tail`.
4. `insertAfterStation()` – Searches for `afterId`, links `newNode->prev`, `newNode->next`, `target->next`, and either `afterNode->prev` or `tail`. Prints step-by-step pointer updates.
5. `deleteStation()` – Searches for `stationId`, handles single-node / head / middle / tail reconnection, prints pointer updates, and releases memory using `free()`.
6. `searchStation()` – Linear scan from `head` matching `stationId` (plus `searchStationByName()` for case-insensitive name lookup).
7. `displayForward()` – Traverses from `head` following `next` pointers until `NULL`.
8. `displayBackward()` – Traverses from `tail` following `prev` pointers until `NULL`.
9. `countStations()` – Counts total nodes by traversing from `head`.
10. `freeAllStations()` – Frees every dynamically allocated node and resets `head = tail = NULL`.

Additional helper: `setStationStatus()` toggles a station between `OPEN` and `CLOSED (Under Maintenance)` **without deleting the node**.

### Circular Doubly Linked List (`src/circular_doubly_linked_list.c`)

1. `createCircularStation()` – Allocates a node whose `prev` and `next` both point to itself.
2. `insertCircularStation()` – Inserts at the end of the ring (between `head->prev` and `head`), preserving all circular links.
3. `deleteCircularStation()` – Deletes a node from the ring while preserving circular links (handles empty, single-node, head, middle, and tail cases).
4. `displayCircularForward()` – Clockwise traversal starting at `head`, visiting each station once and showing wrap-around back to `head`.
5. `displayCircularBackward()` – Anti-clockwise traversal starting at `head->prev`, visiting each station once.
6. `searchCircularStation()` – Searches the ring once using a `do-while` loop.
7. `countCircularStations()` – Counts all nodes in the ring once.
8. `freeCircularStations()` – Breaks `last->next = NULL`, frees every node safely, and resets `*head = NULL`.

Additional helpers: `convertLinearToCircular()` converts the active main metro line into a ring line, and `verifyCircularIntegrity()` checks every `prev`/`next` pair.

## 11. Algorithms

Full step-by-step algorithms and pseudocode for all operations are documented in [docs/algorithms.md](docs/algorithms.md). Key flowcharts are available in [docs/flowchart.md](docs/flowchart.md).

## 12. Time and Space Complexity

Let `n` be the number of stations on the metro line:

| Operation | Finding Target Node | Pointer Update / Work | Overall Time | Space |
|---|---|---|---|---|
| `createStation` / `createCircularStation` | N/A | O(1) | **O(1)** | O(1) |
| `insertAtBeginning` | N/A (uniqueness scan O(n)) | O(1) | **O(1)** links / O(n) with validation | O(1) |
| `insertAtEnd` (with `tail`) | N/A (uniqueness scan O(n)) | O(1) | **O(1)** links / O(n) with validation | O(1) |
| `insertAfterStation` | O(n) | **O(1)** | **O(n)** | O(1) |
| `deleteStation` (by ID) | O(n) | **O(1)** | **O(n)** | O(1) |
| `searchStation` / `searchCircularStation` | O(n) | O(1) | **O(n)** | O(1) |
| `displayForward` / `displayCircularForward` | N/A | O(n) | **O(n)** | O(1) |
| `displayBackward` / `displayCircularBackward` | N/A | O(n) | **O(n)** | O(1) |
| `countStations` / `countCircularStations` | N/A | O(n) | **O(n)** | O(1) |
| `freeAllStations` / `freeCircularStations` | N/A | O(n) | **O(n)** | O(1) |

Detailed reasoning is available in [docs/complexity_analysis.md](docs/complexity_analysis.md).

## 13. Error Handling

The application validates and safely handles:

- Duplicate station IDs (linear and circular).
- Duplicate station names (case-insensitive, trimmed).
- Empty or whitespace-only station names.
- Overly long input strings (buffer-safe `fgets()` with line draining).
- Invalid station IDs (zero, negative, non-numeric, or out of `int` range).
- Deleting a nonexistent station.
- Searching for a nonexistent station.
- Inserting after a nonexistent station.
- Operations on empty linear and circular lists.
- Single-node linear and circular boundary conditions.
- Memory allocation failures (`malloc() == NULL`).
- Invalid menu choices (non-numeric or out-of-range) without infinite loops.
- `EOF` on standard input with clean shutdown and full memory deallocation.

## 14. Sample Input and Output

Verified sample inputs and actual terminal outputs (including Scenarios A–F and error cases) are stored in [sample_input.txt](sample_input.txt).

**Excerpt – Scenario A (Insert `Bus Stand` after `Railway Station`):**

```text
--- Pointer Updates (Insert After 'Railway Station') ---
  1. newNode(Bus Stand)->prev = target(Railway Station)
  2. newNode(Bus Stand)->next = nextStation(College Circle)
  3. target(Railway Station)->next = newNode(Bus Stand)
  4. nextStation(College Circle)->prev = newNode(Bus Stand)
[Success] Station [109] 'Bus Stand' inserted after [103] 'Railway Station'.
```

**Excerpt – Scenario F (Circular Ring Forward Traversal):**

```text
--- Circular Route: Forward / Clockwise Traversal ---
  Station A [201 | OPEN] -> Station B [202 | OPEN] -> Station C [203 | OPEN] -> Station D [204 | OPEN] -> Station A (back to start!)
```

## 15. How to Compile

From inside the `metro-line-station-manager/` directory:

```bash
gcc -Wall -Wextra -std=c11 src/main.c src/doubly_linked_list.c src/circular_doubly_linked_list.c -o metro_manager
```

On Windows, GCC produces `metro_manager.exe` (or explicitly specify `-o metro_manager.exe`).

## 16. How to Run

**Windows (PowerShell):**

```powershell
.\metro_manager.exe
```

**Windows (Command Prompt):**

```cmd
metro_manager.exe
```

**Linux / macOS:**

```bash
./metro_manager
```

You can also open the folder in VS Code and press `Ctrl+Shift+B` to build using `.vscode/tasks.json`.

## 17. Project File Structure

```text
metro-line-station-manager/
├── .vscode/
│   ├── tasks.json
│   └── launch.json
├── src/
│   ├── main.c
│   ├── doubly_linked_list.h
│   ├── doubly_linked_list.c
│   ├── circular_doubly_linked_list.h
│   └── circular_doubly_linked_list.c
├── tests/
│   └── test_cases.md
├── docs/
│   ├── project_explanation.md
│   ├── algorithms.md
│   ├── complexity_analysis.md
│   ├── flowchart.md
│   └── academic_report_content.md
├── screenshots/
│   └── README.md
├── README.md
├── sample_input.txt
├── .gitignore
└── LICENSE
```

## 18. Singly vs Doubly Linked List Comparison

| Feature | Singly Linked List | Doubly Linked List |
|---|---|---|
| Pointers per node | 1 (`next` only) | 2 (`prev` and `next`) |
| Forward traversal | Yes — O(n) | Yes — O(n) |
| Backward traversal | Not direct (needs recursion/stack/reversal) | Yes — O(n) via `prev` |
| Deleting a known node pointer | O(n) to find predecessor | **O(1)** pointer reconnection |
| Inserting before a known node | O(n) to find predecessor | **O(1)** pointer reconnection |
| Memory per node | Lower (1 pointer) | Slightly higher (+1 pointer) |
| Suitability for bidirectional metro | Poor | **Excellent** |

**Justification:** A metro line inherently runs trains in both directions. Storing one extra `prev` pointer per station enables direct reverse traversal and O(1) link reconnection when removing a closed station pointer (once found), making DLL clearly superior to SLL for this problem.

## 19. Conclusion

This project successfully implements a complete, memory-safe **Metro Line Station Manager** in C11 using both a **Doubly Linked List** (linear corridor) and a **Circular Doubly Linked List** (ring line). Every menu operation, pointer invariant, maintenance state transition, circular boundary condition, and error case was verified through automated C tests (81/81 passed) and end-to-end CLI execution.

## 20. SDG 11 Relevance

**SDG 11: Sustainable Cities and Communities** targets safe, resilient, accessible, and sustainable public transport systems (Target 11.2). Reliable metro scheduling depends on accurate route management—seamlessly adding new stations to expand connectivity, closing stations safely during maintenance without disrupting the route structure, and optimizing loop lines to serve dense urban corridors efficiently.
