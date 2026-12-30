# Test Cases & Execution Results

All 20 test cases below were executed against the compiled C11 binaries built with:

```text
gcc (tdm64-1) 4.9.2 -Wall -Wextra -pedantic -std=c11
```

Verification consisted of:
1. **Automated C Unit & Pointer Integrity Test Suite** (`test_runner.exe`): **81 passed, 0 failed**.
2. **End-to-End Interactive CLI Test Runs** (`metro_manager.exe` with piped stdin covering Options 1–13, Circular Submenu Options 1–8, and error paths): **all passed, exited with code 0**.

| # | Test Case | Input / Action | Expected Result | Observed Result | Status |
|---|---|---|---|---|---|
| 1 | Initial station creation | `initDefaultStations()` at startup | 7 default stations (`101`–`107`), `head = Central Station`, `tail = Electronic City`, valid `prev`/`next` | 7 stations created, `head->prev == NULL`, `tail->next == NULL`, integrity valid | **PASS** |
| 2 | Insertion at beginning | Add `[100] North Gate` at head | `head` updated to `100`, `100->next == 101`, `101->prev == 100`, count = 8 | `head` = `100`, count = 8, pointer integrity valid | **PASS** |
| 3 | Insertion at end | Add `[108] South Depot` at tail | `tail` updated to `108`, `107->next == 108`, `108->prev == 107`, count = 9 | `tail` = `108`, count = 9, pointer integrity valid | **PASS** |
| 4 | Insertion after existing station (Scenario A) | Insert `[109] Bus Stand` after `[103] Railway Station`; also insert `[110] Outer Ring` after tail `108` | `103 <-> 109 <-> 104`; inserting after tail updates `tail` to `110` | `103->next == 109`, `109->prev == 103`, `109->next == 104`, `104->prev == 109`; tail updated to `110` | **PASS** |
| 5 | Deletion of first station | Delete `[100] North Gate` | `head` moves to `101`, `101->prev == NULL`, node freed | `head` = `101`, `101->prev == NULL`, integrity valid | **PASS** |
| 6 | Deletion of middle station (Scenario B) | Delete `[104] College Circle` | Neighbors `109` and `105` reconnected (`109 <-> 105`), `104` no longer found | `109->next == 105`, `105->prev == 109`, search(`104`) returns `NULL`, integrity valid | **PASS** |
| 7 | Deletion of last station | Delete `[110] Outer Ring` | `tail` moves to `108`, `108->next == NULL`, node freed | `tail` = `108`, `108->next == NULL`, integrity valid | **PASS** |
| 8 | Search existing station | Search ID `104` & name `"college circle"` (case-insensitive) | Returns matching station node pointer with details | Both ID and case-insensitive name searches returned `College Circle` | **PASS** |
| 9 | Search nonexistent station | Search ID `999` & name `"Ghost Stop"` | Returns `NULL` and prints `[Not Found]` | Returned `NULL`; CLI printed `[Not Found] No station with ID 999 exists on the metro line.` | **PASS** |
| 10 | Forward traversal (Scenario C) | `displayForward(head)` / Option `6` | Visits every station from `head` to `tail`, ending at `NULL` | Visited all stations in exact start-to-end order matching `countStations()` | **PASS** |
| 11 | Backward traversal (Scenario D) | `displayBackward(tail)` / Option `7` | Visits every station from `tail` to `head`, ending at `NULL` | Visited all stations in exact end-to-start order matching `countStations()` | **PASS** |
| 12 | Maintenance status update (Scenario E) | Close `[104] College Circle` (Option `8`), close again, reopen (Option `9`) | Status changes to `CLOSED (Under Maintenance)` without deleting node; closing twice returns 0; reopen restores `OPEN` | Node remained in list (count stayed 11 in unit test / 10 in CLI test); links unchanged; reopen succeeded | **PASS** |
| 13 | Circular insertion | Init default ring (`201`–`204`), insert `[205] Station E`, convert linear to circular | `last->next == head`, `head->prev == last`, count updated, integrity valid | Ring intact for 4 nodes, 5 nodes, and converted 9-node ring (`verifyCircularIntegrity() == 1`) | **PASS** |
| 14 | Circular deletion | Delete head (`201`), middle (`203`), and tail (`205`) from ring | Head updates to `202` when deleting `201`; circular links remain valid throughout | All 3 deletions preserved valid ring links and accurate counts (4 -> 3 -> 2) | **PASS** |
| 15 | Circular forward traversal (Scenario F) | Submenu Option `4` | Prints `Station A -> Station B -> Station C -> Station D -> Station A` and stops after one cycle | Exact ring output printed once with wrap-around indicator and ring check passed | **PASS** |
| 16 | Circular backward traversal | Submenu Option `5` | Prints `Station D -> Station C -> Station B -> Station A -> Station D` and stops after one cycle | Exact anti-clockwise output printed once with wrap-around indicator | **PASS** |
| 17 | Empty list handling | Count, search, delete, insertAfter, maintenance on `NULL` linear & circular lists | No crashes; returns `0` / `NULL` with clear `[Error]` messages | All 9 empty-list checks passed cleanly | **PASS** |
| 18 | Single-node list handling | Insert & delete single node in both linear DLL and circular DLL | Linear: `prev == next == NULL`; Circular: `prev == next == self`; after delete: `head == NULL` | All 11 single-node checks passed cleanly | **PASS** |
| 19 | Duplicate station handling | Duplicate ID (`101`, `201`) & duplicate name (`central station`, `station a`) | Insertion rejected with `[Error] Duplicate ...` in both linear and circular lists | All duplicate checks rejected cleanly | **PASS** |
| 20 | Invalid input handling | Negative ID `-3`/`-5`, ID `0`, empty/spaces name, nonexistent target `999`, menu `abc` and `99` | Rejected gracefully with `[Error]` messages; no infinite loops or crashes | All invalid inputs rejected gracefully; program exited cleanly with code 0 | **PASS** |

## Summary

- **Unit & Pointer Integrity Assertions:** `81 / 81 PASSED` (`0 FAILED`)
- **CLI Menu & Error Path Checks:** `ALL PASSED` (exit code `0`)
- **Compiler Warnings (`-Wall -Wextra -pedantic -std=c11`):** `0 warnings, 0 errors`
