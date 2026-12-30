#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <errno.h>
#include "doubly_linked_list.h"
#include "circular_doubly_linked_list.h"

#define INPUT_BUF_SIZE 256

/* Helper prototypes */
static void clearRemainingLine(void);
static int readLine(const char *prompt, char *buffer, size_t bufSize);
static int readInt(const char *prompt, int *outValue);
static void printMainMenu(void);
static void printCircularMenu(void);
static void handleAddStation(Station **head, Station **tail);
static void handleInsertAfter(Station **head, Station **tail);
static void handleDeleteStation(Station **head, Station **tail);
static void handleSearchStation(const Station *head);
static void handleMaintenanceStatus(Station *head, int openFlag);
static void handleCircularMenu(const Station *linearHead, Station **circularHead);
static void handleCreateCircularRoute(const Station *linearHead, Station **circularHead);
static void showComparisonExplanation(void);
static void printStationDetails(const Station *station);

int main(void) {
    Station *head = NULL;
    Station *tail = NULL;
    Station *circularHead = NULL;

    /* Initialize the default 7 metro stations and default circular ring route */
    initDefaultStations(&head, &tail);
    initDefaultCircularRoute(&circularHead);

    printf("==============================================\n");
    printf("       METRO LINE STATION MANAGER\n");
    printf("       DOUBLY LINKED LIST SYSTEM\n");
    printf("       SDG 11: SUSTAINABLE CITIES\n");
    printf("==============================================\n");
    printf("Initialized %d default stations on the main metro line.\n", countStations(head));
    printf("Initialized %d default stations on the circular ring line.\n", countCircularStations(circularHead));

    int choice = 0;
    while (1) {
        printMainMenu();
        int status = readInt("Enter your choice (1-13): ", &choice);
        if (status == -1) {
            printf("\n[Info] End of input detected. Exiting safely.\n");
            break;
        }
        if (status == 0) {
            printf("[Error] Invalid menu input. Please enter a number between 1 and 13.\n");
            continue;
        }

        switch (choice) {
            case 1:
                displayStationsDetailed(head);
                break;

            case 2:
                handleAddStation(&head, &tail);
                break;

            case 3:
                handleInsertAfter(&head, &tail);
                break;

            case 4:
                handleDeleteStation(&head, &tail);
                break;

            case 5:
                handleSearchStation(head);
                break;

            case 6:
                displayForward(head);
                break;

            case 7:
                displayBackward(tail);
                break;

            case 8:
                handleMaintenanceStatus(head, STATION_CLOSED);
                break;

            case 9:
                handleMaintenanceStatus(head, STATION_OPEN);
                break;

            case 10: {
                int total = countStations(head);
                int openCount = 0;
                const Station *curr = head;
                while (curr != NULL) {
                    if (curr->isOpen) {
                        openCount++;
                    }
                    curr = curr->next;
                }
                printf("\n--- Metro Line Station Count ---\n");
                printf("  Total Stations : %d\n", total);
                printf("  Open Stations  : %d\n", openCount);
                printf("  Closed Stations: %d\n", total - openCount);
                break;
            }

            case 11:
                handleCircularMenu(head, &circularHead);
                break;

            case 12:
                showComparisonExplanation();
                break;

            case 13:
                freeAllStations(&head, &tail);
                freeCircularStations(&circularHead);
                printf("\nAll dynamically allocated station nodes freed safely.\n");
                printf("Exiting Metro Line Station Manager. Have a safe journey!\n");
                return 0;

            default:
                printf("[Error] Invalid choice %d. Please select an option from 1 to 13.\n", choice);
        }
    }

    freeAllStations(&head, &tail);
    freeCircularStations(&circularHead);
    return 0;
}

/* Display main menu */
static void printMainMenu(void) {
    printf("\n==============================================\n");
    printf("       METRO LINE STATION MANAGER\n");
    printf("       DOUBLY LINKED LIST SYSTEM\n");
    printf("       SDG 11: SUSTAINABLE CITIES\n");
    printf("==============================================\n");
    printf("1. Display Metro Stations\n");
    printf("2. Add New Station\n");
    printf("3. Insert Station After Existing Station\n");
    printf("4. Delete Station\n");
    printf("5. Search Station\n");
    printf("6. Display Stations in Forward Direction\n");
    printf("7. Display Stations in Reverse Direction\n");
    printf("8. Close Station for Maintenance\n");
    printf("9. Reopen Station\n");
    printf("10. Display Total Station Count\n");
    printf("11. Circular Metro Line Operations\n");
    printf("12. Doubly vs Singly Linked List Explanation\n");
    printf("13. Exit\n");
    printf("==============================================\n");
}

/* Display circular metro submenu */
static void printCircularMenu(void) {
    printf("\n----------------------------------------------\n");
    printf("     CIRCULAR METRO LINE OPERATIONS\n");
    printf("     (CIRCULAR DOUBLY LINKED LIST)\n");
    printf("----------------------------------------------\n");
    printf("1. Create Circular Metro Route\n");
    printf("2. Add Circular Station\n");
    printf("3. Delete Circular Station\n");
    printf("4. Display Circular Route Forward\n");
    printf("5. Display Circular Route Backward\n");
    printf("6. Search Circular Station\n");
    printf("7. Count Circular Stations\n");
    printf("8. Return to Main Menu\n");
    printf("----------------------------------------------\n");
}

/* Discard unread characters up to and including the next newline */
static void clearRemainingLine(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
        /* discard */
    }
}

/* Read a line safely, strip newline, trim spaces. Returns 1 ok, 0 empty/overflow, -1 EOF */
static int readLine(const char *prompt, char *buffer, size_t bufSize) {
    if (prompt != NULL) {
        printf("%s", prompt);
        fflush(stdout);
    }

    if (fgets(buffer, (int)bufSize, stdin) == NULL) {
        return -1;
    }

    size_t len = strlen(buffer);
    if (len > 0 && buffer[len - 1] != '\n') {
        int extra = getchar();
        if (extra != '\n' && extra != EOF) {
            clearRemainingLine();
            printf("[Error] Input exceeds maximum supported length of %lu characters.\n",
                   (unsigned long)(bufSize - 1));
            return 0;
        }
    } else if (len > 0 && buffer[len - 1] == '\n') {
        buffer[len - 1] = '\0';
    }

    trimWhitespace(buffer);
    if (buffer[0] == '\0') {
        return 0;
    }
    return 1;
}

/* Read and validate a full integer line using strtol. Returns 1 ok, 0 invalid, -1 EOF */
static int readInt(const char *prompt, int *outValue) {
    char buf[INPUT_BUF_SIZE];
    int lineStatus = readLine(prompt, buf, sizeof(buf));
    if (lineStatus <= 0) {
        return lineStatus;
    }

    char *endptr = NULL;
    errno = 0;
    long val = strtol(buf, &endptr, 10);

    if (endptr == buf || *endptr != '\0') {
        return 0;
    }

    if (errno == ERANGE || val < INT_MIN || val > INT_MAX) {
        printf("[Error] Integer '%s' is out of range (%d to %d).\n", buf, INT_MIN, INT_MAX);
        return 0;
    }

    *outValue = (int)val;
    return 1;
}

/* Print detailed info for a single found station */
static void printStationDetails(const Station *station) {
    if (station == NULL) {
        return;
    }
    printf("  Station ID   : %d\n", station->stationId);
    printf("  Station Name : %s\n", station->stationName);
    printf("  Status       : %s\n", getStatusText(station->isOpen));
    printf("  Prev Station : %s\n", (station->prev != NULL) ? station->prev->stationName : "NULL (Start Terminal)");
    printf("  Next Station : %s\n", (station->next != NULL) ? station->next->stationName : "NULL (End Terminal)");
}

/* Option 2: Add new station at beginning or end */
static void handleAddStation(Station **head, Station **tail) {
    int posChoice = 0;
    int newId = 0;
    char newName[STATION_NAME_LEN];

    printf("\n--- Add New Station ---\n");
    printf("  1. Add at Beginning (New Starting Terminal)\n");
    printf("  2. Add at End (New Ending Terminal)\n");

    int status = readInt("Select position (1-2): ", &posChoice);
    if (status == -1) return;
    if (status == 0 || (posChoice != 1 && posChoice != 2)) {
        printf("[Error] Invalid position choice. Please select 1 or 2.\n");
        return;
    }

    status = readInt("Enter new Station ID (positive integer): ", &newId);
    if (status == -1) return;
    if (status == 0 || !isValidStationId(newId)) {
        printf("[Error] Invalid station ID. Please enter a positive integer.\n");
        return;
    }

    status = readLine("Enter new Station Name: ", newName, sizeof(newName));
    if (status == -1) return;
    if (status == 0 || !isValidStationName(newName)) {
        printf("[Error] Station name cannot be empty.\n");
        return;
    }

    if (posChoice == 1) {
        insertAtBeginning(head, tail, newId, newName);
    } else {
        insertAtEnd(head, tail, newId, newName);
    }
}

/* Option 3: Insert a new station immediately after an existing station */
static void handleInsertAfter(Station **head, Station **tail) {
    int afterId = 0;
    int newId = 0;
    char newName[STATION_NAME_LEN];

    if (*head == NULL) {
        printf("\n[Error] Metro line is empty. Add a station first using option 2.\n");
        return;
    }

    printf("\n--- Insert Station After Existing Station ---\n");
    int status = readInt("Enter existing Station ID after which to insert: ", &afterId);
    if (status == -1) return;
    if (status == 0 || !isValidStationId(afterId)) {
        printf("[Error] Invalid target station ID. Please enter a positive integer.\n");
        return;
    }

    if (searchStation(*head, afterId) == NULL) {
        printf("[Error] Station ID %d does not exist on the metro line.\n", afterId);
        return;
    }

    status = readInt("Enter new Station ID (positive integer): ", &newId);
    if (status == -1) return;
    if (status == 0 || !isValidStationId(newId)) {
        printf("[Error] Invalid new station ID. Please enter a positive integer.\n");
        return;
    }

    status = readLine("Enter new Station Name: ", newName, sizeof(newName));
    if (status == -1) return;
    if (status == 0 || !isValidStationName(newName)) {
        printf("[Error] Station name cannot be empty.\n");
        return;
    }

    insertAfterStation(head, tail, afterId, newId, newName);
}

/* Option 4: Delete a station permanently from the doubly linked list */
static void handleDeleteStation(Station **head, Station **tail) {
    int stationId = 0;

    if (*head == NULL) {
        printf("\n[Error] Metro line is empty. Nothing to delete.\n");
        return;
    }

    printf("\n--- Delete Station (Permanent Node Removal) ---\n");
    printf("Note: To temporarily close a station for maintenance without deleting it, use Option 8.\n");

    int status = readInt("Enter Station ID to delete: ", &stationId);
    if (status == -1) return;
    if (status == 0 || !isValidStationId(stationId)) {
        printf("[Error] Invalid station ID. Please enter a positive integer.\n");
        return;
    }

    deleteStation(head, tail, stationId);
}

/* Option 5: Search station by ID or name */
static void handleSearchStation(const Station *head) {
    if (head == NULL) {
        printf("\n[Error] Metro line is empty. Cannot search.\n");
        return;
    }

    int searchMode = 0;
    printf("\n--- Search Metro Station ---\n");
    printf("  1. Search by Station ID\n");
    printf("  2. Search by Station Name\n");

    int status = readInt("Select search method (1-2): ", &searchMode);
    if (status == -1) return;
    if (status == 0 || (searchMode != 1 && searchMode != 2)) {
        printf("[Error] Invalid search option. Please select 1 or 2.\n");
        return;
    }

    Station *found = NULL;
    if (searchMode == 1) {
        int id = 0;
        status = readInt("Enter Station ID to search: ", &id);
        if (status == -1) return;
        if (status == 0 || !isValidStationId(id)) {
            printf("[Error] Invalid station ID. Please enter a positive integer.\n");
            return;
        }
        found = searchStation(head, id);
        if (found == NULL) {
            printf("[Not Found] No station with ID %d exists on the metro line.\n", id);
            return;
        }
    } else {
        char name[STATION_NAME_LEN];
        status = readLine("Enter Station Name to search: ", name, sizeof(name));
        if (status == -1) return;
        if (status == 0 || !isValidStationName(name)) {
            printf("[Error] Station name cannot be empty.\n");
            return;
        }
        found = searchStationByName(head, name);
        if (found == NULL) {
            printf("[Not Found] No station named '%s' exists on the metro line.\n", name);
            return;
        }
    }

    printf("\n[Found] Station details:\n");
    printStationDetails(found);
}

/* Options 8 and 9: Close or reopen a station for maintenance */
static void handleMaintenanceStatus(Station *head, int openFlag) {
    if (head == NULL) {
        printf("\n[Error] Metro line is empty.\n");
        return;
    }

    int stationId = 0;
    if (openFlag == STATION_CLOSED) {
        printf("\n--- Close Station for Maintenance ---\n");
        printf("Note: Station status will change to CLOSED without deleting the node.\n");
    } else {
        printf("\n--- Reopen Station After Maintenance ---\n");
    }

    int status = readInt("Enter Station ID: ", &stationId);
    if (status == -1) return;
    if (status == 0 || !isValidStationId(stationId)) {
        printf("[Error] Invalid station ID. Please enter a positive integer.\n");
        return;
    }

    setStationStatus(head, stationId, openFlag);
}

/* Submenu Option 1: Create / reset a circular metro route */
static void handleCreateCircularRoute(const Station *linearHead, Station **circularHead) {
    int mode = 0;
    printf("\n--- Create Circular Metro Route ---\n");
    printf("  1. Load Default Ring Route (Station A -> Station B -> Station C -> Station D -> Station A)\n");
    printf("  2. Convert Current Main Metro Line into a Circular Ring Line\n");
    printf("  3. Create Custom Circular Route\n");

    int status = readInt("Select option (1-3): ", &mode);
    if (status == -1) return;
    if (status == 0 || mode < 1 || mode > 3) {
        printf("[Error] Invalid option. Please select 1, 2, or 3.\n");
        return;
    }

    if (mode == 1) {
        initDefaultCircularRoute(circularHead);
        printf("[Success] Default circular route created (4 stations).\n");
        displayCircularForward(*circularHead);
    } else if (mode == 2) {
        if (convertLinearToCircular(linearHead, circularHead)) {
            printf("[Success] Main metro line converted into a circular ring line (%d stations).\n",
                   countCircularStations(*circularHead));
            displayCircularForward(*circularHead);
        }
    } else {
        int n = 0;
        status = readInt("Enter number of stations for the new ring route (1-50): ", &n);
        if (status == -1) return;
        if (status == 0 || n < 1 || n > 50) {
            printf("[Error] Please enter a count between 1 and 50.\n");
            return;
        }

        Station *newRing = NULL;
        for (int i = 0; i < n; i++) {
            int id = 0;
            char name[STATION_NAME_LEN];

            printf("\nStation %d of %d:\n", i + 1, n);
            status = readInt("  Enter Station ID: ", &id);
            if (status == -1) {
                freeCircularStations(&newRing);
                return;
            }
            if (status == 0 || !isValidStationId(id)) {
                printf("[Error] Invalid ID. Re-enter this station.\n");
                i--;
                continue;
            }

            status = readLine("  Enter Station Name: ", name, sizeof(name));
            if (status == -1) {
                freeCircularStations(&newRing);
                return;
            }
            if (status == 0 || !isValidStationName(name)) {
                printf("[Error] Invalid name. Re-enter this station.\n");
                i--;
                continue;
            }

            if (!insertCircularStation(&newRing, id, name)) {
                i--;
            }
        }

        freeCircularStations(circularHead);
        *circularHead = newRing;
        printf("\n[Success] Custom circular route created with %d station(s).\n",
               countCircularStations(*circularHead));
        displayCircularForward(*circularHead);
    }
}

/* Option 11: Circular Metro Line Operations submenu */
static void handleCircularMenu(const Station *linearHead, Station **circularHead) {
    int choice = 0;
    while (1) {
        printCircularMenu();
        int status = readInt("Enter circular menu choice (1-8): ", &choice);
        if (status == -1) {
            return;
        }
        if (status == 0) {
            printf("[Error] Invalid input. Please enter a number between 1 and 8.\n");
            continue;
        }

        switch (choice) {
            case 1:
                handleCreateCircularRoute(linearHead, circularHead);
                break;

            case 2: {
                int id = 0;
                char name[STATION_NAME_LEN];
                printf("\n--- Add Station to Circular Ring ---\n");
                status = readInt("Enter new Station ID (positive integer): ", &id);
                if (status == -1) return;
                if (status == 0 || !isValidStationId(id)) {
                    printf("[Error] Invalid station ID. Please enter a positive integer.\n");
                    break;
                }
                status = readLine("Enter new Station Name: ", name, sizeof(name));
                if (status == -1) return;
                if (status == 0 || !isValidStationName(name)) {
                    printf("[Error] Station name cannot be empty.\n");
                    break;
                }
                insertCircularStation(circularHead, id, name);
                break;
            }

            case 3: {
                int id = 0;
                if (*circularHead == NULL) {
                    printf("\n[Error] Circular route is empty. Nothing to delete.\n");
                    break;
                }
                printf("\n--- Delete Station from Circular Ring ---\n");
                status = readInt("Enter Station ID to delete: ", &id);
                if (status == -1) return;
                if (status == 0 || !isValidStationId(id)) {
                    printf("[Error] Invalid station ID. Please enter a positive integer.\n");
                    break;
                }
                deleteCircularStation(circularHead, id);
                break;
            }

            case 4:
                displayCircularForward(*circularHead);
                break;

            case 5:
                displayCircularBackward(*circularHead);
                break;

            case 6: {
                if (*circularHead == NULL) {
                    printf("\n[Error] Circular route is empty. Cannot search.\n");
                    break;
                }
                int id = 0;
                printf("\n--- Search Circular Station ---\n");
                status = readInt("Enter Station ID to search: ", &id);
                if (status == -1) return;
                if (status == 0 || !isValidStationId(id)) {
                    printf("[Error] Invalid station ID. Please enter a positive integer.\n");
                    break;
                }
                Station *found = searchCircularStation(*circularHead, id);
                if (found == NULL) {
                    printf("[Not Found] Station ID %d is not on the circular ring line.\n", id);
                } else {
                    printf("\n[Found] Circular station details:\n");
                    printf("  Station ID   : %d\n", found->stationId);
                    printf("  Station Name : %s\n", found->stationName);
                    printf("  Status       : %s\n", getStatusText(found->isOpen));
                    printf("  Prev Station : %s\n", found->prev->stationName);
                    printf("  Next Station : %s\n", found->next->stationName);
                }
                break;
            }

            case 7:
                printf("\n--- Circular Ring Station Count ---\n");
                printf("  Total Stations in Ring: %d\n", countCircularStations(*circularHead));
                printf("  Ring Pointer Integrity: %s\n",
                       verifyCircularIntegrity(*circularHead) ? "VALID" : "BROKEN");
                break;

            case 8:
                printf("Returning to Main Menu...\n");
                return;

            default:
                printf("[Error] Invalid choice %d. Please select an option from 1 to 8.\n", choice);
        }
    }
}

/* Option 12: Educational comparison of DLL vs SLL and Circular DLL benefits */
static void showComparisonExplanation(void) {
    printf("\n======================================================================\n");
    printf("   WHY DOUBLY LINKED LIST IS BETTER THAN SINGLY LINKED LIST\n");
    printf("   (AND BENEFITS OF CIRCULAR DOUBLY LINKED LIST FOR RING LINES)\n");
    printf("======================================================================\n");
    printf("\n1. Feature Comparison (Singly vs Doubly Linked List):\n");
    printf("   %-28s | %-20s | %-20s\n", "Feature", "Singly Linked List", "Doubly Linked List");
    printf("   -------------------------------------------------------------------\n");
    printf("   %-28s | %-20s | %-20s\n", "Pointers per node", "1 (next only)", "2 (prev and next)");
    printf("   %-28s | %-20s | %-20s\n", "Forward traversal", "Yes - O(n)", "Yes - O(n)");
    printf("   %-28s | %-20s | %-20s\n", "Backward traversal", "Not direct", "Yes - O(n) via prev");
    printf("   %-28s | %-20s | %-20s\n", "Delete a given node ptr", "O(n) to find prev", "O(1) pointer update");
    printf("   %-28s | %-20s | %-20s\n", "Insert before given node", "O(n) to find prev", "O(1) pointer update");
    printf("   %-28s | %-20s | %-20s\n", "Reverse train simulation", "Requires stack/rev", "Natural with prev");
    printf("   %-28s | %-20s | %-20s\n", "Memory overhead", "Lower (1 pointer)", "Slightly higher (2)");
    printf("\n2. Why Metro Lines Specifically Need a Doubly Linked List:\n");
    printf("   - Real metro trains run in BOTH directions (Forward & Reverse).\n");
    printf("   - Passengers and controllers must move to previous OR next stop.\n");
    printf("   - Removing a closed station pointer only needs node->prev and\n");
    printf("     node->next (no extra full scan from head once node is located).\n");
    printf("   - Slightly higher memory (one extra pointer per station) is\n");
    printf("     negligible compared to the flexibility and speed gained.\n");
    printf("\n3. Benefit of Converting to a Circular Doubly Linked List (Ring Line):\n");
    printf("   - Linear DLL ends at NULL (train must terminate and reverse).\n");
    printf("   - Circular DLL connects last->next = head and head->prev = last.\n");
    printf("   - Trains loop continuously clockwise OR anti-clockwise without\n");
    printf("     special NULL boundary checks or turn-around logic.\n");
    printf("   - Ideal for loop/belt metro lines serving an entire city.\n");
    printf("======================================================================\n");
}
