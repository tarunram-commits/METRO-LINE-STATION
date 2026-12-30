# Project Explanation: Metro Line Station Manager

**Q5 | CO3 | L5 | SDG 11 – Sustainable Cities and Communities**

## 1. Overview

The **Metro Line Station Manager** models a real-world bidirectional metro corridor using a **Doubly Linked List (DLL)** and extends the same node design into a **Circular Doubly Linked List (CDLL)** for a continuous loop/ring metro line.

The codebase is intentionally modular and easy to explain during a college viva:
- `src/doubly_linked_list.h` & `src/doubly_linked_list.c` — station node definition, linear DLL operations, maintenance status toggle, and validation helpers.
- `src/circular_doubly_linked_list.h` & `src/circular_doubly_linked_list.c` — circular ring operations reusing the exact same `Station` structure, plus linear-to-circular conversion and ring integrity verification.
- `src/main.c` — clean menu-driven CLI, input safety (`fgets()` + `strtol()`), and educational comparison screen.

## 2. How Each Part of the Problem Statement Is Solved

### Part (a): Model the line as a Doubly Linked List
```c
typedef struct Station {
    int stationId;
    char stationName[100];
    int isOpen;
    struct Station *prev;
    struct Station *next;
} Station;
```
- Each node represents one metro station allocated dynamically on the heap with `malloc()`.
- `prev` connects toward the starting terminal (`head`); `next` connects toward the ending terminal (`tail`).
- Maintaining both `head` and `tail` allows immediate forward and backward traversal.

### Part (b): Insert after a station & Delete a closed station
- **Insertion (`insertAfterStation`)**: Locates the target station by ID (`O(n)`), then rewires up to 4 pointers (`newNode->prev`, `newNode->next`, `target->next`, and `afterNode->prev` or `*tail`) in `O(1)`. Every step is printed so students can trace the exact pointer updates.
- **Deletion (`deleteStation`)**: Locates the station by ID (`O(n)`), handles all four cases (single-node, head, middle, tail) in `O(1)` pointer updates, prints the reconnection steps, and frees the node with `free()`.
- **Maintenance Closure vs Deletion**: `setStationStatus()` changes `isOpen` between `1` (`OPEN`) and `0` (`CLOSED (Under Maintenance)`) **without deleting the node**—useful when a station is temporarily closed for repairs and will reopen soon. `deleteStation()` physically removes the node from memory.

### Part (c): Convert to a Circular Doubly Linked List & Evaluate the Benefit
- Reuses the exact same `Station` struct.
- Maintains the invariant: `head->prev == last` and `last->next == head`.
- A single-node ring points to itself (`node->prev == node` and `node->next == node`).
- Option `11 -> 1 -> 2` converts the active linear main line directly into a circular ring line.
- **Benefit Evaluation**:
  - Linear DLL requires a train to stop at `NULL` and reverse direction.
  - Circular DLL lets trains loop continuously clockwise (`next`) or anti-clockwise (`prev`) with no `NULL` end checks, making it ideal for city loop/belt lines.
  - The trade-off is careful loop termination (`do { ... } while (curr != head);`) and breaking the cycle before calling `free()`.

### Part (d): Why Doubly Linked List Is Better Than Singly Linked List Here
- A **Singly Linked List (SLL)** only stores `next`, so moving backward requires restarting from `head`, reversing the list, or using an auxiliary stack.
- Metro trains operate in **both directions**, so direct `prev` links match the physical problem naturally.
- When removing a known node pointer, DLL reconnects `target->prev->next` and `target->next->prev` in **O(1)** without needing an extra scan from `head` to find the predecessor.
- Storing one extra pointer per station is a minimal memory cost compared to the clarity and efficiency gained.

## 3. Viva Quick-Reference Q&A

1. **Why use `Station **head` instead of `Station *head` in insert/delete functions?**
   Because inserting at the beginning or deleting the first/last node changes which node `head` (or `tail`) points to. Passing a double pointer lets the function update the caller's pointer directly.
2. **Why does circular traversal use `do-while` instead of `while`?**
   Because at the start, `curr == head`. A `while (curr != head)` loop would never execute even once, whereas `do-while` visits `head` first and stops right when it wraps back to `head`.
3. **What happens if you forget to break the circle in `freeCircularStations()`?**
   A `while (curr != NULL)` loop would run forever and cause undefined behavior (double-free / use-after-free). Setting `last->next = NULL` turns it into a safe linear list for cleanup.
4. **Why is `fgets()` + `strtol()` safer than `scanf("%d")`?**
   `scanf("%d")` leaves invalid characters in `stdin`, causing infinite loops if a user types letters like `abc`. `fgets()` + `strtol()` consumes the whole line safely and checks for non-numeric characters and integer overflow.
