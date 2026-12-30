# Algorithms & Pseudocode

This document presents step-by-step algorithms matching the exact C11 implementation in `src/`.

---

## 1. Create Station (`createStation`)

1. If `stationId <= 0`, print an invalid ID error and return `NULL`.
2. If `stationName` is empty, whitespace-only, or length `>= 100`, print an error and return `NULL`.
3. Copy and trim leading/trailing whitespace from `stationName`.
4. Allocate `newNode = malloc(sizeof(Station))`.
5. If `newNode == NULL`, print memory allocation failure and return `NULL`.
6. Set `newNode->stationId = stationId`, `newNode->stationName = cleanName`, `newNode->isOpen = isOpen`, `newNode->prev = NULL`, `newNode->next = NULL`.
7. Return `newNode`.

---

## 2. Insert at Beginning (`insertAtBeginning`)

1. Validate unique `stationId` and case-insensitively unique `stationName`.
2. Create `newNode = createStation(stationId, stationName, STATION_OPEN)`.
3. If `*head == NULL` (empty list):
   - Set `*head = newNode` and `*tail = newNode`.
4. Else:
   - `newNode->next = *head`
   - `newNode->prev = NULL`
   - `(*head)->prev = newNode`
   - `*head = newNode`
5. Print pointer updates and return success (`1`).

---

## 3. Insert at End (`insertAtEnd`)

1. Validate unique `stationId` and case-insensitively unique `stationName`.
2. Create `newNode = createStation(stationId, stationName, STATION_OPEN)`.
3. If `*head == NULL` (empty list):
   - Set `*head = newNode` and `*tail = newNode`.
4. Else:
   - `newNode->prev = *tail`
   - `newNode->next = NULL`
   - `(*tail)->next = newNode`
   - `*tail = newNode`
5. Print pointer updates and return success (`1`).

---

## 4. Insert After a Given Station (`insertAfterStation`)

```text
FUNCTION insertAfterStation(head, tail, afterId, newId, newName):
    IF *head == NULL:
        PRINT error (empty list)
        RETURN 0
    target = searchStation(*head, afterId)
    IF target == NULL:
        PRINT error (target not found)
        RETURN 0
    IF NOT validateUniqueStation(*head, newId, newName):
        RETURN 0
    newNode = createStation(newId, newName, STATION_OPEN)
    IF newNode == NULL:
        RETURN 0

    afterNode = target->next
    newNode->prev = target
    newNode->next = afterNode
    target->next = newNode

    IF afterNode != NULL:
        afterNode->prev = newNode
    ELSE:
        *tail = newNode

    PRINT pointer update trace
    RETURN 1
END FUNCTION
```

---

## 5. Delete Station (`deleteStation`)

```text
FUNCTION deleteStation(head, tail, stationId):
    IF *head == NULL:
        PRINT error (empty list)
        RETURN 0
    target = searchStation(*head, stationId)
    IF target == NULL:
        PRINT error (station not found)
        RETURN 0

    IF target->prev == NULL AND target->next == NULL:      // Single node
        *head = NULL
        *tail = NULL
    ELSE IF target->prev == NULL:                          // Head node
        *head = target->next
        (*head)->prev = NULL
    ELSE IF target->next == NULL:                          // Tail node
        *tail = target->prev
        (*tail)->next = NULL
    ELSE:                                                  // Middle node
        target->prev->next = target->next
        target->next->prev = target->prev

    free(target)
    RETURN 1
END FUNCTION
```

---

## 6. Search Station (`searchStation`)

1. Initialize `curr = head`.
2. While `curr != NULL`:
   - If `curr->stationId == stationId`, return `curr`.
   - Advance `curr = curr->next`.
3. Return `NULL`.

---

## 7. Forward & Backward Traversal

**Forward (`displayForward`):**
1. If `head == NULL`, print empty-line message and return.
2. Initialize `curr = head`.
3. While `curr != NULL`: print station details, set `curr = curr->next`.

**Backward (`displayBackward`):**
1. If `tail == NULL`, print empty-line message and return.
2. Initialize `curr = tail`.
3. While `curr != NULL`: print station details, set `curr = curr->prev`.

---

## 8. Maintenance Status Update (`setStationStatus`)

1. Locate `target = searchStation(head, stationId)`.
2. If `target == NULL`, print not-found error and return `0`.
3. If `target->isOpen == desiredStatus`, print informational message and return `0`.
4. Set `target->isOpen = desiredStatus` (node stays linked in memory).
5. Return `1`.

---

## 9. Circular Doubly Linked List Operations

### Create Circular Node (`createCircularStation`)
1. Allocate node via `createStation()`.
2. Set `node->prev = node` and `node->next = node`.
3. Return `node`.

### Insert Circular Station (`insertCircularStation`)
1. Validate ID, name, and uniqueness across the ring.
2. Create self-linked `newNode = createCircularStation()`.
3. If `*head == NULL`: set `*head = newNode`.
4. Else:
   - `first = *head`, `last = first->prev`
   - `newNode->next = first`
   - `newNode->prev = last`
   - `last->next = newNode`
   - `first->prev = newNode`

### Delete Circular Station (`deleteCircularStation`)
1. If `*head == NULL`, print error and return `0`.
2. Search ring with `do-while` loop to find `target`.
3. If `target == NULL`, print error and return `0`.
4. If `target->next == target` (single node): set `*head = NULL`.
5. Else:
   - `target->prev->next = target->next`
   - `target->next->prev = target->prev`
   - If `target == *head`, set `*head = target->next`.
6. Call `free(target)`.

### Circular Traversal (Forward / Backward)
- **Forward:** Start at `curr = head`; repeat `print(curr); curr = curr->next;` while `curr != head`.
- **Backward:** Start at `start = head->prev`, `curr = start`; repeat `print(curr); curr = curr->prev;` while `curr != start`.

### Free Circular List (`freeCircularStations`)
1. If `*head == NULL`, return.
2. Set `last = (*head)->prev` and break the cycle with `last->next = NULL`.
3. Traverse and `free()` each node until `NULL`.
4. Set `*head = NULL`.
