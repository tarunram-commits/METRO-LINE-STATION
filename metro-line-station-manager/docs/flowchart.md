# System Flowcharts

## 1. Main Application Workflow

```mermaid
flowchart TD
    A["Start Program"] --> B["Initialize Default 7 Linear Stations & 4 Circular Stations"]
    B --> C["Display Main Menu (Options 1-13)"]
    C --> D{"Read & Validate Choice"}
    D -- "Invalid / Out of range" --> E["Print Error Message"] --> C
    D -- "1" --> F["Display Stations Table"] --> C
    D -- "2" --> G["Add at Beginning or End"] --> C
    D -- "3" --> H["Insert Station After Existing ID"] --> C
    D -- "4" --> I["Delete Station Permanently"] --> C
    D -- "5" --> J["Search by ID or Name"] --> C
    D -- "6 / 7" --> K["Forward / Backward Traversal"] --> C
    D -- "8 / 9" --> L["Close / Reopen Station (Maintenance)"] --> C
    D -- "10" --> M["Display Open/Closed/Total Count"] --> C
    D -- "11" --> N["Circular Metro Line Submenu (1-8)"] --> C
    D -- "12" --> O["DLL vs SLL Comparison Explanation"] --> C
    D -- "13 or EOF" --> P["Free Linear & Circular Lists"] --> Q["End Program"]
```

## 2. Insert After Existing Station (`insertAfterStation`)

```mermaid
flowchart TD
    A["Start insertAfterStation"] --> B{"head == NULL?"}
    B -- "Yes" --> E1["Print Empty List Error & Return 0"]
    B -- "No" --> C["target = searchStation(head, afterId)"]
    C --> D{"target == NULL?"}
    D -- "Yes" --> E2["Print Not Found Error & Return 0"]
    D -- "No" --> F{"Unique ID & Valid Name?"}
    F -- "No" --> E3["Print Validation Error & Return 0"]
    F -- "Yes" --> G["Allocate newNode with malloc()"]
    G --> H{"newNode == NULL?"}
    H -- "Yes" --> E4["Print Memory Error & Return 0"]
    H -- "No" --> I["afterNode = target->next; newNode->prev = target; newNode->next = afterNode; target->next = newNode"]
    I --> J{"afterNode != NULL?"}
    J -- "Yes" --> K["afterNode->prev = newNode"]
    J -- "No" --> L["*tail = newNode"]
    K --> M["Print Pointer Updates & Return 1"]
    L --> M
```

## 3. Delete Station (`deleteStation`)

```mermaid
flowchart TD
    A["Start deleteStation"] --> B{"head == NULL?"}
    B -- "Yes" --> E1["Print Empty List Error & Return 0"]
    B -- "No" --> C["target = searchStation(head, stationId)"]
    C --> D{"target == NULL?"}
    D -- "Yes" --> E2["Print Not Found Error & Return 0"]
    D -- "No" --> F{"prev == NULL AND next == NULL?"}
    F -- "Yes (Single)" --> G["head = NULL; tail = NULL"]
    F -- "No" --> H{"prev == NULL?"}
    H -- "Yes (Head)" --> I["head = target->next; head->prev = NULL"]
    H -- "No" --> J{"next == NULL?"}
    J -- "Yes (Tail)" --> K["tail = target->prev; tail->next = NULL"]
    J -- "No (Middle)" --> L["target->prev->next = target->next; target->next->prev = target->prev"]
    G --> M["free(target)"]
    I --> M
    K --> M
    L --> M
    M --> N["Print Success & Return 1"]
```

## 4. Circular Doubly Linked List Structure & Traversal

```mermaid
flowchart LR
    S1["Station A (201)"] <--> S2["Station B (202)"]
    S2 <--> S3["Station C (203)"]
    S3 <--> S4["Station D (204)"]
    S4 <--> S1
```
