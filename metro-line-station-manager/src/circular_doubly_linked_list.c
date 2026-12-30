#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "circular_doubly_linked_list.h"

/* Allocate a single-node circular doubly linked station (points to itself) */
Station *createCircularStation(int stationId, const char *stationName, int isOpen) {
    Station *node = createStation(stationId, stationName, isOpen);
    if (node == NULL) {
        return NULL;
    }

    /* Single-node circular invariant: prev and next point to itself */
    node->prev = node;
    node->next = node;
    return node;
}

/* Search for a station ID in a circular doubly linked list (visits each node once) */
Station *searchCircularStation(const Station *head, int stationId) {
    if (head == NULL) {
        return NULL;
    }

    const Station *curr = head;
    do {
        if (curr->stationId == stationId) {
            return (Station *)curr;
        }
        curr = curr->next;
    } while (curr != head);

    return NULL;
}

/* Search for a station name (case-insensitive) in a circular doubly linked list */
Station *searchCircularStationByName(const Station *head, const char *stationName) {
    if (head == NULL || !isValidStationName(stationName)) {
        return NULL;
    }

    char cleanName[STATION_NAME_LEN];
    strncpy(cleanName, stationName, STATION_NAME_LEN - 1);
    cleanName[STATION_NAME_LEN - 1] = '\0';
    trimWhitespace(cleanName);

    const Station *curr = head;
    do {
        if (equalsIgnoreCase(curr->stationName, cleanName)) {
            return (Station *)curr;
        }
        curr = curr->next;
    } while (curr != head);

    return NULL;
}

/* Insert a new station at the end of the circular ring (just before head) */
int insertCircularStation(Station **head, int stationId, const char *stationName) {
    if (head == NULL) {
        return 0;
    }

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

    if (searchCircularStation(*head, stationId) != NULL) {
        printf("[Error] Duplicate station ID %d already exists on the circular ring line.\n", stationId);
        return 0;
    }

    if (searchCircularStationByName(*head, cleanName) != NULL) {
        printf("[Error] Duplicate station name '%s' already exists on the circular ring line.\n", cleanName);
        return 0;
    }

    Station *newNode = createCircularStation(stationId, cleanName, STATION_OPEN);
    if (newNode == NULL) {
        return 0;
    }

    printf("\n--- Circular Pointer Updates (Insert '%s') ---\n", newNode->stationName);
    if (*head == NULL) {
        *head = newNode;
        printf("  1. Circular list was empty.\n");
        printf("  2. head = [%d: %s]\n", newNode->stationId, newNode->stationName);
        printf("  3. Self-loop created: newNode->prev = newNode, newNode->next = newNode\n");
    } else {
        Station *first = *head;
        Station *last = first->prev;

        newNode->next = first;
        newNode->prev = last;
        last->next = newNode;
        first->prev = newNode;

        printf("  1. newNode(%s)->next = head(%s)\n", newNode->stationName, first->stationName);
        printf("  2. newNode(%s)->prev = last(%s)\n", newNode->stationName, last->stationName);
        printf("  3. last(%s)->next = newNode(%s)\n", last->stationName, newNode->stationName);
        printf("  4. head(%s)->prev = newNode(%s)\n", first->stationName, newNode->stationName);
    }

    printf("[Success] Station [%d] '%s' added to the circular metro ring.\n",
           newNode->stationId, newNode->stationName);
    return 1;
}

/* Delete a station from the circular doubly linked list while preserving ring links */
int deleteCircularStation(Station **head, int stationId) {
    if (head == NULL) {
        return 0;
    }

    if (*head == NULL) {
        printf("[Error] The circular metro route is empty. Nothing to delete.\n");
        return 0;
    }

    if (!isValidStationId(stationId)) {
        printf("[Error] Invalid station ID %d. Station ID must be a positive integer.\n", stationId);
        return 0;
    }

    Station *target = searchCircularStation(*head, stationId);
    if (target == NULL) {
        printf("[Error] Station ID %d not found on the circular ring line.\n", stationId);
        return 0;
    }

    printf("\n--- Circular Pointer Updates (Delete '%s') ---\n", target->stationName);

    if (target->next == target && target->prev == target) {
        /* Only one station in the circular ring */
        *head = NULL;
        printf("  1. '%s' was the only station in the circular ring.\n", target->stationName);
        printf("  2. head updated to NULL (ring is now empty).\n");
    } else {
        Station *prevNode = target->prev;
        Station *nextNode = target->next;

        prevNode->next = nextNode;
        nextNode->prev = prevNode;

        printf("  1. prevStation(%s)->next = nextStation(%s)\n",
               prevNode->stationName, nextNode->stationName);
        printf("  2. nextStation(%s)->prev = prevStation(%s)\n",
               nextNode->stationName, prevNode->stationName);

        if (target == *head) {
            *head = nextNode;
            printf("  3. Deleted node was head; head updated to %s.\n", nextNode->stationName);
        }
    }

    int deletedId = target->stationId;
    char deletedName[STATION_NAME_LEN];
    strncpy(deletedName, target->stationName, STATION_NAME_LEN - 1);
    deletedName[STATION_NAME_LEN - 1] = '\0';

    printf("  -> Releasing memory for station [%d] '%s' using free().\n", deletedId, deletedName);
    free(target);

    printf("[Success] Station [%d] '%s' removed from the circular metro ring.\n",
           deletedId, deletedName);
    return 1;
}

/* Display circular route in forward (clockwise) direction, visiting each station once */
void displayCircularForward(const Station *head) {
    printf("\n--- Circular Route: Forward / Clockwise Traversal ---\n");
    if (head == NULL) {
        printf("  (Circular metro route is empty.)\n");
        return;
    }

    const Station *curr = head;
    printf("  ");
    do {
        printf("%s [%d | %s] -> ",
               curr->stationName,
               curr->stationId,
               curr->isOpen ? "OPEN" : "CLOSED");
        curr = curr->next;
    } while (curr != head);
    printf("%s (back to start!)\n\n", head->stationName);

    curr = head;
    int pos = 1;
    do {
        printf("  Stop %d: [ID: %d] %s | prev=%s | next=%s\n",
               pos++,
               curr->stationId,
               curr->stationName,
               curr->prev->stationName,
               curr->next->stationName);
        curr = curr->next;
    } while (curr != head);

    printf("  Ring check: last(%s)->next == head(%s) | head(%s)->prev == last(%s)\n",
           head->prev->stationName, head->prev->next->stationName,
           head->stationName, head->prev->stationName);
}

/* Display circular route in backward (anti-clockwise) direction, visiting each station once */
void displayCircularBackward(const Station *head) {
    printf("\n--- Circular Route: Backward / Anti-Clockwise Traversal ---\n");
    if (head == NULL) {
        printf("  (Circular metro route is empty.)\n");
        return;
    }

    const Station *start = head->prev; /* Last station moves backward to head */
    const Station *curr = start;

    printf("  ");
    do {
        printf("%s [%d | %s] -> ",
               curr->stationName,
               curr->stationId,
               curr->isOpen ? "OPEN" : "CLOSED");
        curr = curr->prev;
    } while (curr != start);
    printf("%s (back to last station!)\n\n", start->stationName);

    curr = start;
    int pos = 1;
    do {
        printf("  Stop %d: [ID: %d] %s | prev=%s | next=%s\n",
               pos++,
               curr->stationId,
               curr->stationName,
               curr->prev->stationName,
               curr->next->stationName);
        curr = curr->prev;
    } while (curr != start);
}

/* Count the number of stations in the circular doubly linked list */
int countCircularStations(const Station *head) {
    if (head == NULL) {
        return 0;
    }

    int count = 0;
    const Station *curr = head;
    do {
        count++;
        curr = curr->next;
    } while (curr != head);

    return count;
}

/* Free all nodes in the circular doubly linked list safely without infinite looping */
void freeCircularStations(Station **head) {
    if (head == NULL || *head == NULL) {
        return;
    }

    Station *first = *head;
    Station *last = first->prev;

    /* Break the circle so we can free nodes cleanly like a linear list */
    last->next = NULL;

    Station *curr = first;
    while (curr != NULL) {
        Station *nextNode = curr->next;
        free(curr);
        curr = nextNode;
    }

    *head = NULL;
}

/* Initialize the default demo ring: Station A -> Station B -> Station C -> Station D -> Station A */
void initDefaultCircularRoute(Station **head) {
    static const struct {
        int id;
        const char *name;
    } ringDefaults[] = {
        {201, "Station A"},
        {202, "Station B"},
        {203, "Station C"},
        {204, "Station D"}
    };

    freeCircularStations(head);

    size_t n = sizeof(ringDefaults) / sizeof(ringDefaults[0]);
    for (size_t i = 0; i < n; i++) {
        Station *newNode = createCircularStation(ringDefaults[i].id, ringDefaults[i].name, STATION_OPEN);
        if (newNode == NULL) {
            freeCircularStations(head);
            return;
        }
        if (*head == NULL) {
            *head = newNode;
        } else {
            Station *first = *head;
            Station *last = first->prev;
            newNode->next = first;
            newNode->prev = last;
            last->next = newNode;
            first->prev = newNode;
        }
    }
}

/* Copy the current linear doubly linked list into a new circular doubly linked ring line */
int convertLinearToCircular(const Station *linearHead, Station **circularHead) {
    if (circularHead == NULL) {
        return 0;
    }

    if (linearHead == NULL) {
        printf("[Error] The linear metro line is empty. Nothing to convert.\n");
        return 0;
    }

    Station *newRing = NULL;
    const Station *curr = linearHead;
    while (curr != NULL) {
        Station *node = createCircularStation(curr->stationId, curr->stationName, curr->isOpen);
        if (node == NULL) {
            freeCircularStations(&newRing);
            return 0;
        }

        if (newRing == NULL) {
            newRing = node;
        } else {
            Station *first = newRing;
            Station *last = first->prev;
            node->next = first;
            node->prev = last;
            last->next = node;
            first->prev = node;
        }
        curr = curr->next;
    }

    freeCircularStations(circularHead);
    *circularHead = newRing;
    return 1;
}

/* Verify that every prev/next link in the circular list forms a valid bidirectional ring */
int verifyCircularIntegrity(const Station *head) {
    if (head == NULL) {
        return 1;
    }

    const Station *curr = head;
    do {
        if (curr->next == NULL || curr->prev == NULL) {
            return 0;
        }
        if (curr->next->prev != curr || curr->prev->next != curr) {
            return 0;
        }
        curr = curr->next;
    } while (curr != head);

    return 1;
}
