# Time and Space Complexity Analysis

Let **n** be the number of stations currently stored in the metro line (or circular ring).

---

## 1. Operation-by-Operation Complexity

### Linear Doubly Linked List

| Operation | Search / Locate Phase | Pointer Update / Action | Total Time Complexity | Auxiliary Space |
|---|---|---|---|---|
| `createStation()` | None | Allocate & initialize 1 node | **O(1)** | O(1) |
| `insertAtBeginning()` | O(n) uniqueness check | **O(1)** (update 4 pointers) | **O(n)** (O(1) link update) | O(1) |
| `insertAtEnd()` (with `tail`) | O(n) uniqueness check | **O(1)** (update 4 pointers) | **O(n)** (O(1) link update) | O(1) |
| `insertAfterStation()` | O(n) to find `afterId` + uniqueness check | **O(1)** (update 4 pointers) | **O(n)** (O(1) link update) | O(1) |
| `deleteStation(id)` | O(n) to locate `stationId` | **O(1)** (reconnect 2 pointers + `free`) | **O(n)** (O(1) link update) | O(1) |
| `searchStation(id)` | O(n) linear scan | O(1) comparison | **O(n)** | O(1) |
| `searchStationByName()` | O(n) linear scan | O(k) name comparison (k ≤ 99) | **O(n)** | O(1) |
| `setStationStatus()` | O(n) to locate `stationId` | **O(1)** integer flag update | **O(n)** | O(1) |
| `displayForward()` | Visits every node once | O(1) print per node | **O(n)** | O(1) |
| `displayBackward()` | Visits every node once via `prev` | O(1) print per node | **O(n)** | O(1) |
| `countStations()` | Visits every node once | O(1) increment | **O(n)** | O(1) |
| `freeAllStations()` | Visits every node once | O(1) `free()` | **O(n)** | O(1) |

### Circular Doubly Linked List

| Operation | Search / Locate Phase | Pointer Update / Action | Total Time Complexity | Auxiliary Space |
|---|---|---|---|---|
| `createCircularStation()` | None | Set `prev = next = self` | **O(1)** | O(1) |
| `insertCircularStation()` | O(n) uniqueness check | **O(1)** using `head->prev` as `last` | **O(n)** (O(1) link update) | O(1) |
| `deleteCircularStation(id)` | O(n) to locate `stationId` | **O(1)** reconnect + `free` | **O(n)** (O(1) link update) | O(1) |
| `searchCircularStation(id)` | O(n) single-cycle scan | O(1) comparison | **O(n)** | O(1) |
| `displayCircularForward()` | Visits each node once (`do-while`) | O(1) print per node | **O(n)** | O(1) |
| `displayCircularBackward()` | Visits each node once (`do-while`) | O(1) print per node | **O(n)** | O(1) |
| `countCircularStations()` | Visits each node once | O(1) increment | **O(n)** | O(1) |
| `convertLinearToCircular()` | Traverses n linear nodes | O(1) insert per node using `head->prev` | **O(n)** | O(n) (new ring copy) |
| `freeCircularStations()` | Break cycle in O(1), free n nodes | O(1) `free()` | **O(n)** | O(1) |

---

## 2. Key Distinction: Locating a Node vs Updating Pointers

A common misconception is claiming insertion after a station or deletion is purely O(1) or purely O(n) without explanation:

- **Finding the station by ID** requires walking from `head` through up to `n` stations → **O(n)**.
- **Modifying the pointers** once you hold the node pointer (`target`) takes only a **constant number of assignments** (2–4 pointers) regardless of whether the metro line has 7 stations or 700 stations → **O(1)**.
- By contrast, in a **Singly Linked List**, even if you are handed a pointer to `target`, deleting `target` still costs **O(n)** because you must scan from `head` to discover `target`'s predecessor.

---

## 3. Space Complexity

- **Storage for `n` stations:** **O(n)** (each `Station` node holds `int stationId`, `char stationName[100]`, `int isOpen`, `struct Station *prev`, and `struct Station *next`).
- **Auxiliary space for operations:** **O(1)** for all traversal, insertion, deletion, counting, and search functions (no recursion stack, no temporary arrays). Only `convertLinearToCircular()` allocates a separate ring copy of size **O(n)**.
- **DLL vs SLL Memory Trade-off:** A DLL stores one extra pointer per station (8 bytes on 64-bit systems), which is negligible compared to the station record itself (~128 bytes) and vastly simplifies bidirectional traversal and deletion.
