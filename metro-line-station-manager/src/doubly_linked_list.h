#ifndef DOUBLY_LINKED_LIST_H
#define DOUBLY_LINKED_LIST_H

#include <stddef.h>

#define STATION_NAME_LEN 100
#define STATION_OPEN 1
#define STATION_CLOSED 0

/* Node structure representing a single metro station */
typedef struct Station {
    int stationId;
    char stationName[STATION_NAME_LEN];
    int isOpen;
    struct Station *prev;
    struct Station *next;
} Station;

/* Core Doubly Linked List operations */
Station *createStation(int stationId, const char *stationName, int isOpen);
int insertAtBeginning(Station **head, Station **tail, int stationId, const char *stationName);
int insertAtEnd(Station **head, Station **tail, int stationId, const char *stationName);
int insertAfterStation(Station **head, Station **tail, int afterId, int newId, const char *newName);
int deleteStation(Station **head, Station **tail, int stationId);
Station *searchStation(const Station *head, int stationId);
void displayForward(const Station *head);
void displayBackward(const Station *tail);
int countStations(const Station *head);
void freeAllStations(Station **head, Station **tail);

/* Additional station management and validation helpers */
Station *searchStationByName(const Station *head, const char *stationName);
int setStationStatus(Station *head, int stationId, int isOpen);
void displayStationsDetailed(const Station *head);
void initDefaultStations(Station **head, Station **tail);
int isValidStationId(int stationId);
int isValidStationName(const char *stationName);
void trimWhitespace(char *str);
int equalsIgnoreCase(const char *a, const char *b);
const char *getStatusText(int isOpen);

#endif /* DOUBLY_LINKED_LIST_H */
