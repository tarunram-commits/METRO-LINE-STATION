#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "doubly_linked_list.h"

/* Return human-readable status label for a station */
const char *getStatusText(int isOpen) {
    return isOpen ? "OPEN" : "CLOSED (Under Maintenance)";
}

/* Validate that station ID is a positive integer */
int isValidStationId(int stationId) {
    return stationId > 0;
}

/* Trim leading and trailing whitespace from a mutable string in place */
void trimWhitespace(char *str) {
    if (str == NULL) {
        return;
    }

    size_t len = strlen(str);
    size_t start = 0;

    while (start < len && isspace((unsigned char)str[start])) {
        start++;
    }

    size_t end = len;
    while (end > start && isspace((unsigned char)str[end - 1])) {
        end--;
    }

    size_t newLen = end - start;
    if (start > 0 && newLen > 0) {
        memmove(str, str + start, newLen);
    }
    str[newLen] = '\0';
}

/* Validate that station name is non-empty and contains at least one non-space character */
int isValidStationName(const char *stationName) {
    if (stationName == NULL) {
        return 0;
    }

    size_t len = strlen(stationName);
    if (len == 0 || len >= STATION_NAME_LEN) {
        return 0;
    }

    for (size_t i = 0; i < len; i++) {
        if (!isspace((unsigned char)stationName[i])) {
            return 1;
        }
    }

    return 0;
}

/* Case-insensitive string equality helper (C11 portable, no strcasecmp dependency) */
int equalsIgnoreCase(const char *a, const char *b) {
    if (a == NULL || b == NULL) {
        return 0;
    }

    while (*a != '\0' && *b != '\0') {
        if (tolower((unsigned char)*a) != tolower((unsigned char)*b)) {
            return 0;
        }
        a++;
        b++;
    }

    return (*a == '\0' && *b == '\0');
}

/* Dynamically allocate and initialize a new metro station node */
Station *createStation(int stationId, const char *stationName, int isOpen) {
    if (!isValidStationId(stationId)) {
        printf("[Error] Invalid station ID %d. Station ID must be a positive integer.\n", stationId);
        return NULL;
    }

    if (!isValidStationName(stationName)) {
        printf("[Error] Station name cannot be empty or exceed %d characters.\n", STATION_NAME_LEN - 1);
        return NULL;
    }

    char cleanName[STATION_NAME_LEN];
    strncpy(cleanName, stationName, STATION_NAME_LEN - 1);
    cleanName[STATION_NAME_LEN - 1] = '\0';
    trimWhitespace(cleanName);

    Station *newNode = (Station *)malloc(sizeof(Station));
    if (newNode == NULL) {
        printf("[Error] Memory allocation failed while creating station '%s'.\n", cleanName);
        return NULL;
    }

    newNode->stationId = stationId;
    strncpy(newNode->stationName, cleanName, STATION_NAME_LEN - 1);
    newNode->stationName[STATION_NAME_LEN - 1] = '\0';
    newNode->isOpen = isOpen ? STATION_OPEN : STATION_CLOSED;
    newNode->prev = NULL;
    newNode->next = NULL;

    return newNode;
}

/* Internal validation for uniqueness before insertion */
static int validateUniqueStation(const Station *head, int stationId, const char *stationName) {
    if (!isValidStationId(stationId)) {
        printf("[Error] Invalid station ID %d. Station ID must be a positive integer.\n", stationId);
        return 0;
    }

    if (!isValidStationName(stationName)) {
        printf("[Error] Station name cannot be empty or whitespace only.\n");
        return 0;
    }

    char cleanName[STATION_NAME_LEN];
    strncpy(cleanName, stationName, STATION_NAME_LEN - 1);
    cleanName[STATION_NAME_LEN - 1] = '\0';
    trimWhitespace(cleanName);

    if (searchStation(head, stationId) != NULL) {
        printf("[Error] Duplicate station ID %d already exists on the metro line.\n", stationId);
        return 0;
    }

    if (searchStationByName(head, cleanName) != NULL) {
        printf("[Error] Duplicate station name '%s' already exists on the metro line.\n", cleanName);
        return 0;
    }

    return 1;
}

/* Insert a new station at the beginning (head) of the doubly linked list */
int insertAtBeginning(Station **head, Station **tail, int stationId, const char *stationName) {
    if (head == NULL || tail == NULL) {
        return 0;
    }

    if (!validateUniqueStation(*head, stationId, stationName)) {
        return 0;
    }

    Station *newNode = createStation(stationId, stationName, STATION_OPEN);
    if (newNode == NULL) {
        return 0;
    }

    printf("\n--- Pointer Updates (Insert at Beginning) ---\n");
    if (*head == NULL) {
        *head = newNode;
        *tail = newNode;
        printf("  1. List was empty.\n");
        printf("  2. head = [%d: %s], tail = [%d: %s]\n",
               newNode->stationId, newNode->stationName,
               newNode->stationId, newNode->stationName);
        printf("  3. newNode->prev = NULL, newNode->next = NULL\n");
    } else {
        Station *oldHead = *head;
        newNode->next = oldHead;
        newNode->prev = NULL;
        oldHead->prev = newNode;
        *head = newNode;
        printf("  1. newNode->next = oldHead (%s)\n", oldHead->stationName);
        printf("  2. newNode->prev = NULL\n");
        printf("  3. oldHead(%s)->prev = newNode (%s)\n", oldHead->stationName, newNode->stationName);
        printf("  4. head updated to %s\n", newNode->stationName);
    }

    printf("[Success] Station [%d] '%s' added at the beginning of the metro line.\n",
           newNode->stationId, newNode->stationName);
    return 1;
}

/* Insert a new station at the end (tail) of the doubly linked list */
int insertAtEnd(Station **head, Station **tail, int stationId, const char *stationName) {
    if (head == NULL || tail == NULL) {
        return 0;
    }

    if (!validateUniqueStation(*head, stationId, stationName)) {
        return 0;
    }

    Station *newNode = createStation(stationId, stationName, STATION_OPEN);
    if (newNode == NULL) {
        return 0;
    }

    printf("\n--- Pointer Updates (Insert at End) ---\n");
    if (*head == NULL) {
        *head = newNode;
        *tail = newNode;
        printf("  1. List was empty.\n");
        printf("  2. head = [%d: %s], tail = [%d: %s]\n",
               newNode->stationId, newNode->stationName,
               newNode->stationId, newNode->stationName);
        printf("  3. newNode->prev = NULL, newNode->next = NULL\n");
    } else {
        Station *oldTail = *tail;
        newNode->prev = oldTail;
        newNode->next = NULL;
        oldTail->next = newNode;
        *tail = newNode;
        printf("  1. newNode->prev = oldTail (%s)\n", oldTail->stationName);
        printf("  2. newNode->next = NULL\n");
        printf("  3. oldTail(%s)->next = newNode (%s)\n", oldTail->stationName, newNode->stationName);
        printf("  4. tail updated to %s\n", newNode->stationName);
    }

    printf("[Success] Station [%d] '%s' added at the end of the metro line.\n",
           newNode->stationId, newNode->stationName);
    return 1;
}

/* Insert a new station immediately after a given station ID */
int insertAfterStation(Station **head, Station **tail, int afterId, int newId, const char *newName) {
    if (head == NULL || tail == NULL) {
        return 0;
    }

    if (*head == NULL) {
        printf("[Error] The metro line is empty. Cannot insert after station ID %d.\n", afterId);
        return 0;
    }

    if (!isValidStationId(afterId)) {
        printf("[Error] Invalid target station ID %d. Station ID must be a positive integer.\n", afterId);
        return 0;
    }

    Station *target = searchStation(*head, afterId);
    if (target == NULL) {
        printf("[Error] Station ID %d not found. Insertion cancelled.\n", afterId);
        return 0;
    }

    if (!validateUniqueStation(*head, newId, newName)) {
        return 0;
    }

    Station *newNode = createStation(newId, newName, STATION_OPEN);
    if (newNode == NULL) {
        return 0;
    }

    Station *afterNode = target->next;

    newNode->prev = target;
    newNode->next = afterNode;
    target->next = newNode;

    printf("\n--- Pointer Updates (Insert After '%s') ---\n", target->stationName);
    printf("  1. newNode(%s)->prev = target(%s)\n", newNode->stationName, target->stationName);

    if (afterNode != NULL) {
        afterNode->prev = newNode;
        printf("  2. newNode(%s)->next = nextStation(%s)\n", newNode->stationName, afterNode->stationName);
        printf("  3. target(%s)->next = newNode(%s)\n", target->stationName, newNode->stationName);
        printf("  4. nextStation(%s)->prev = newNode(%s)\n", afterNode->stationName, newNode->stationName);
    } else {
        *tail = newNode;
        printf("  2. newNode(%s)->next = NULL (inserted at end of line)\n", newNode->stationName);
        printf("  3. target(%s)->next = newNode(%s)\n", target->stationName, newNode->stationName);
        printf("  4. tail updated to %s\n", newNode->stationName);
    }

    printf("[Success] Station [%d] '%s' inserted after [%d] '%s'.\n",
           newNode->stationId, newNode->stationName,
           target->stationId, target->stationName);
    return 1;
}

/* Physically delete a station node from the doubly linked list by station ID */
int deleteStation(Station **head, Station **tail, int stationId) {
    if (head == NULL || tail == NULL) {
        return 0;
    }

    if (*head == NULL) {
        printf("[Error] The metro line is empty. Nothing to delete.\n");
        return 0;
    }

    if (!isValidStationId(stationId)) {
        printf("[Error] Invalid station ID %d. Station ID must be a positive integer.\n", stationId);
        return 0;
    }

    Station *target = searchStation(*head, stationId);
    if (target == NULL) {
        printf("[Error] Station ID %d not found on the metro line. Deletion cancelled.\n", stationId);
        return 0;
    }

    printf("\n--- Pointer Updates (Delete '%s') ---\n", target->stationName);

    if (target->prev == NULL && target->next == NULL) {
        /* Only one station in the list */
        *head = NULL;
        *tail = NULL;
        printf("  1. '%s' was the only station on the line.\n", target->stationName);
        printf("  2. head = NULL, tail = NULL\n");
    } else if (target->prev == NULL) {
        /* Deleting head station */
        Station *nextNode = target->next;
        *head = nextNode;
        nextNode->prev = NULL;
        printf("  1. '%s' was the first (head) station.\n", target->stationName);
        printf("  2. head updated to nextStation(%s)\n", nextNode->stationName);
        printf("  3. nextStation(%s)->prev = NULL\n", nextNode->stationName);
    } else if (target->next == NULL) {
        /* Deleting tail station */
        Station *prevNode = target->prev;
        *tail = prevNode;
        prevNode->next = NULL;
        printf("  1. '%s' was the last (tail) station.\n", target->stationName);
        printf("  2. tail updated to prevStation(%s)\n", prevNode->stationName);
        printf("  3. prevStation(%s)->next = NULL\n", prevNode->stationName);
    } else {
        /* Deleting middle station */
        Station *prevNode = target->prev;
        Station *nextNode = target->next;
        prevNode->next = nextNode;
        nextNode->prev = prevNode;
        printf("  1. prevStation(%s)->next = nextStation(%s)\n",
               prevNode->stationName, nextNode->stationName);
        printf("  2. nextStation(%s)->prev = prevStation(%s)\n",
               nextNode->stationName, prevNode->stationName);
    }

    printf("  -> Releasing memory for station [%d] '%s' using free().\n",
           target->stationId, target->stationName);

    int deletedId = target->stationId;
    char deletedName[STATION_NAME_LEN];
    strncpy(deletedName, target->stationName, STATION_NAME_LEN - 1);
    deletedName[STATION_NAME_LEN - 1] = '\0';

    free(target);

    printf("[Success] Station [%d] '%s' permanently removed from the metro line.\n",
           deletedId, deletedName);
    return 1;
}

/* Search for a station by its unique station ID; returns pointer or NULL */
Station *searchStation(const Station *head, int stationId) {
    const Station *curr = head;
    while (curr != NULL) {
        if (curr->stationId == stationId) {
            return (Station *)curr;
        }
        curr = curr->next;
    }
    return NULL;
}

/* Search for a station by its name (case-insensitive); returns pointer or NULL */
Station *searchStationByName(const Station *head, const char *stationName) {
    if (!isValidStationName(stationName)) {
        return NULL;
    }

    char cleanName[STATION_NAME_LEN];
    strncpy(cleanName, stationName, STATION_NAME_LEN - 1);
    cleanName[STATION_NAME_LEN - 1] = '\0';
    trimWhitespace(cleanName);

    const Station *curr = head;
    while (curr != NULL) {
        if (equalsIgnoreCase(curr->stationName, cleanName)) {
            return (Station *)curr;
        }
        curr = curr->next;
    }
    return NULL;
}

/* Update a station's OPEN / CLOSED maintenance status without deleting it */
int setStationStatus(Station *head, int stationId, int isOpen) {
    if (head == NULL) {
        printf("[Error] The metro line is empty.\n");
        return 0;
    }

    if (!isValidStationId(stationId)) {
        printf("[Error] Invalid station ID %d. Station ID must be a positive integer.\n", stationId);
        return 0;
    }

    Station *target = searchStation(head, stationId);
    if (target == NULL) {
        printf("[Error] Station ID %d not found on the metro line.\n", stationId);
        return 0;
    }

    int desired = isOpen ? STATION_OPEN : STATION_CLOSED;
    if (target->isOpen == desired) {
        printf("[Info] Station [%d] '%s' is already %s.\n",
               target->stationId, target->stationName, getStatusText(target->isOpen));
        return 0;
    }

    target->isOpen = desired;
    printf("[Success] Station [%d] '%s' status changed to %s.\n",
           target->stationId, target->stationName, getStatusText(target->isOpen));
    printf("          (Node remains in the doubly linked list; prev/next links unchanged.)\n");
    return 1;
}

/* Traverse and display all stations from head (start) to tail (end) */
void displayForward(const Station *head) {
    printf("\n--- Forward Traversal (Start Terminal -> End Terminal) ---\n");
    if (head == NULL) {
        printf("  (Metro line is empty. No stations to display.)\n");
        return;
    }

    const Station *curr = head;
    int pos = 1;

    printf("  NULL <- ");
    while (curr != NULL) {
        printf("[%d: %s | %s]",
               curr->stationId,
               curr->stationName,
               curr->isOpen ? "OPEN" : "CLOSED");
        if (curr->next != NULL) {
            printf(" <-> ");
        }
        curr = curr->next;
    }
    printf(" -> NULL\n\n");

    curr = head;
    while (curr != NULL) {
        printf("  Stop %d: [ID: %d] %s - %s\n",
               pos++,
               curr->stationId,
               curr->stationName,
               getStatusText(curr->isOpen));
        curr = curr->next;
    }
}

/* Traverse and display all stations from tail (end) to head (start) */
void displayBackward(const Station *tail) {
    printf("\n--- Backward Traversal (End Terminal -> Start Terminal) ---\n");
    if (tail == NULL) {
        printf("  (Metro line is empty. No stations to display.)\n");
        return;
    }

    const Station *curr = tail;
    int pos = 1;

    printf("  NULL <- ");
    while (curr != NULL) {
        printf("[%d: %s | %s]",
               curr->stationId,
               curr->stationName,
               curr->isOpen ? "OPEN" : "CLOSED");
        if (curr->prev != NULL) {
            printf(" <-> ");
        }
        curr = curr->prev;
    }
    printf(" -> NULL\n\n");

    curr = tail;
    while (curr != NULL) {
        printf("  Stop %d: [ID: %d] %s - %s\n",
               pos++,
               curr->stationId,
               curr->stationName,
               getStatusText(curr->isOpen));
        curr = curr->prev;
    }
}

/* Display a formatted table showing every station with its prev/next links */
void displayStationsDetailed(const Station *head) {
    printf("\n==========================================================================================\n");
    printf("  METRO LINE STATIONS (DOUBLY LINKED LIST)\n");
    printf("==========================================================================================\n");
    if (head == NULL) {
        printf("  (Metro line is currently empty. Add stations to begin.)\n");
        printf("==========================================================================================\n");
        return;
    }

    printf("  %-5s %-20s %-26s %-17s %-17s\n",
           "ID", "Station Name", "Status", "Prev Station", "Next Station");
    printf("------------------------------------------------------------------------------------------\n");

    const Station *curr = head;
    int openCount = 0;
    int closedCount = 0;

    while (curr != NULL) {
        const char *prevName = (curr->prev != NULL) ? curr->prev->stationName : "NULL";
        const char *nextName = (curr->next != NULL) ? curr->next->stationName : "NULL";
        if (curr->isOpen) {
            openCount++;
        } else {
            closedCount++;
        }

        printf("  %-5d %-20s %-26s %-17s %-17s\n",
               curr->stationId,
               curr->stationName,
               getStatusText(curr->isOpen),
               prevName,
               nextName);
        curr = curr->next;
    }

    printf("------------------------------------------------------------------------------------------\n");
    printf("  Total: %d station(s) | Open: %d | Closed (Maintenance): %d\n",
           openCount + closedCount, openCount, closedCount);
    printf("==========================================================================================\n");
}

/* Count the total number of station nodes in the doubly linked list */
int countStations(const Station *head) {
    int count = 0;
    const Station *curr = head;
    while (curr != NULL) {
        count++;
        curr = curr->next;
    }
    return count;
}

/* Free all dynamically allocated station nodes and reset head and tail pointers */
void freeAllStations(Station **head, Station **tail) {
    if (head == NULL || tail == NULL) {
        return;
    }

    Station *curr = *head;
    while (curr != NULL) {
        Station *nextNode = curr->next;
        free(curr);
        curr = nextNode;
    }

    *head = NULL;
    *tail = NULL;
}

/* Initialize the metro line silently with the 7 default fictional stations */
void initDefaultStations(Station **head, Station **tail) {
    static const struct {
        int id;
        const char *name;
    } defaults[] = {
        {101, "Central Station"},
        {102, "City Market"},
        {103, "Railway Station"},
        {104, "College Circle"},
        {105, "Tech Park"},
        {106, "Airport Terminal"},
        {107, "Electronic City"}
    };

    size_t n = sizeof(defaults) / sizeof(defaults[0]);
    for (size_t i = 0; i < n; i++) {
        Station *newNode = createStation(defaults[i].id, defaults[i].name, STATION_OPEN);
        if (newNode == NULL) {
            return;
        }
        if (*head == NULL) {
            *head = newNode;
            *tail = newNode;
        } else {
            newNode->prev = *tail;
            (*tail)->next = newNode;
            *tail = newNode;
        }
    }
}
