# Academic Report Content: Metro Line Station Manager

> **Note:** No reference PDF report was attached in this session. Institutional headers, certificates, acknowledgements, student details, faculty signatures, and assessment rubric details are marked with `[PLACEHOLDER]` tags below so you can copy them directly from your college template without fabricated data. Replace each `[PLACEHOLDER]` and insert real screenshots from `screenshots/` before generating the final PDF.

---

## Cover / Title Page Fields

- **Institution:** `[PLACEHOLDER: Institution / College Name]`
- **Department:** `[PLACEHOLDER: Department Name]`
- **Academic Year:** `[PLACEHOLDER: Academic Year]`
- **Course:** `[PLACEHOLDER: Course Name & Course Code]`
- **Project Title:** **Q5. Metro Line Station Manager Using Doubly Linked List**
- **Mapping:** **CO3 | L5 | SDG 11: Sustainable Cities and Communities**
- **Student Name(s) & USN / Roll No.:** `[PLACEHOLDER: Student Name(s) and USN(s)]`
- **Faculty Guide:** `[PLACEHOLDER: Faculty Name & Designation]`

## Certificate & Acknowledgement

- Preserve the exact institutional certificate and acknowledgement layout from your college report template.
- Insert actual names, dates, and signatures only (`[PLACEHOLDER: HOD Name]`, `[PLACEHOLDER: Guide Signature]`).

## Course Objectives, Course Outcomes & Rubric

- Preserve the exact Course Objectives, CO3 statement, Bloom's Level L5 mapping, and Assessment Rubric from your official syllabus/PDF template.

---

## 1. Introduction

Public metro networks rely on trains travelling efficiently in both directions across a sequence of urban stations. As a city expands, planners must insert new stations along existing corridors, temporarily close stations for maintenance without breaking the route map, or permanently remove decommissioned stations. Loop/ring lines further allow continuous circular service without terminating trains.

This project implements the **Metro Line Station Manager** in C (C11) using a **Doubly Linked List (DLL)** for a bidirectional corridor and a **Circular Doubly Linked List (CDLL)** for a ring metro line. It aligns with **SDG 11 (Sustainable Cities and Communities)** by modeling reliable, adaptable urban mass-transit routing.

## 2. Objectives

1. Model a bidirectional metro line using a dynamically allocated Doubly Linked List.
2. Define the `Station` node structure with `prev` and `next` pointers and maintenance status.
3. Implement insertion (at beginning, at end, and after a specified station), deletion, searching (by ID and name), counting, forward/backward traversal, and memory cleanup.
4. Distinguish temporary maintenance closure (`isOpen = 0`) from permanent node deletion (`free()`).
5. Convert the design into a Circular Doubly Linked List for a ring line and evaluate its benefits.
6. Justify why a Doubly Linked List is superior to a Singly Linked List for this problem.
7. Validate all user inputs and boundary conditions (empty list, single node, duplicates, invalid IDs, nonexistent nodes).

## 3. Problem Statement

> "A metro line must allow trains to run in both directions. New stations are added and temporarily closed stations are removed during maintenance.
>
> (a) Model the line as a doubly linked list and define the node structure.
>
> (b) Write functions to insert a new station after a given station and to delete a closed station.
>
> (c) Convert the design to a circular doubly linked list for a ring line and evaluate the benefit.
>
> (d) Justify why a doubly linked list is better than a singly linked list here."

## 4. Concept of Doubly Linked List

A Doubly Linked List stores nodes linked in both directions through two self-referential pointers: `prev` and `next`. Maintaining `head` and `tail` pointers allows forward traversal starting from the first station (`head->prev == NULL`) and reverse traversal starting from the last station (`tail->next == NULL`).

## 5. Concept of Circular Doubly Linked List

In a Circular Doubly Linked List, the last node's `next` points back to `head`, and `head`'s `prev` points to the last node. A single-node ring points to itself in both directions (`node->prev == node && node->next == node`). Traversal uses a `do-while` loop to stop after visiting each station exactly once.

**Benefit Evaluation:** For a city ring/belt line, a circular doubly linked list eliminates terminal `NULL` boundaries so trains run continuously clockwise or anti-clockwise without special turn-around logic.

## 6. Why Doubly Linked List Is Better Than Singly Linked List

| Aspect | Singly Linked List | Doubly Linked List |
|---|---|---|
| Links per node | 1 (`next`) | 2 (`prev`, `next`) |
| Reverse train traversal | Indirect (requires stack/reversal) | Direct via `prev` pointer |
| Deleting a known station node | O(n) scan to locate predecessor | O(1) pointer update |
| Inserting before a known station | O(n) scan to locate predecessor | O(1) pointer update |
| Memory cost | Slightly lower | +1 pointer per node |

Because metro trains run in both directions, the extra `prev` pointer directly models the domain and enables O(1) link reconnection once a target node is found.

## 7. Node Structure

```c
typedef struct Station {
    int stationId;
    char stationName[100];
    int isOpen;
    struct Station *prev;
    struct Station *next;
} Station;
```

## 8. Algorithms

Include the algorithms documented in `docs/algorithms.md` (Node Creation, Insert at Beginning/End, Insert After Station, Delete Station, Search, Forward/Backward Traversal, Maintenance Toggle, Circular Operations, and Freeing Memory).

## 9. Flowchart

Include the Mermaid flowcharts rendered from `docs/flowchart.md` (Main Menu Workflow, `insertAfterStation`, `deleteStation`, and Circular Ring Diagram).

## 10. Program Implementation

Include the complete modular C11 source files from this repository:
- `src/doubly_linked_list.h`
- `src/doubly_linked_list.c`
- `src/circular_doubly_linked_list.h`
- `src/circular_doubly_linked_list.c`
- `src/main.c`

## 11. Sample Input and Output

Paste verified outputs from `sample_input.txt` and real terminal screenshots captured in `screenshots/`.

## 12. Testing and Result Analysis

Include the verified 20-row table from `tests/test_cases.md`:
- Automated C unit & pointer integrity suite: **81 passed, 0 failed**.
- End-to-end CLI execution covering all 13 main menu options, 8 circular submenu options, and invalid inputs: **all passed, exit code 0**.
- Compiled cleanly with `gcc -Wall -Wextra -pedantic -std=c11` with **0 warnings, 0 errors**.

## 13. Time and Space Complexity

Include the summary table from `docs/complexity_analysis.md`, highlighting the distinction between **O(n)** searching to locate a station ID and **O(1)** pointer updates during insertion and deletion.

## 14. Conclusion

The Metro Line Station Manager demonstrates how dynamic **Doubly Linked Lists** and **Circular Doubly Linked Lists** solve real-world bidirectional transit routing problems in C11. Separating temporary maintenance closure from physical node removal, printing pointer-update traces, enforcing thorough input validation, and verifying pointer integrity across empty, single-node, and multi-node cases result in a clean, maintainable, and viva-ready implementation aligned with SDG 11.

## 15. GitHub Repository Link

- **Repository URL:** `[PLACEHOLDER: Paste GitHub URL after pushing metro-line-station-manager]`
