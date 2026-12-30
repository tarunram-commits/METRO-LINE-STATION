#ifndef CIRCULAR_DOUBLY_LINKED_LIST_H
#define CIRCULAR_DOUBLY_LINKED_LIST_H

#include "doubly_linked_list.h"

/* Core Circular Doubly Linked List operations (reuses Station node structure) */
Station *createCircularStation(int stationId, const char *stationName, int isOpen);
int insertCircularStation(Station **head, int stationId, const char *stationName);
int deleteCircularStation(Station **head, int stationId);
void displayCircularForward(const Station *head);
void displayCircularBackward(const Station *head);
Station *searchCircularStation(const Station *head, int stationId);
int countCircularStations(const Station *head);
void freeCircularStations(Station **head);

/* Additional circular route helpers */
Station *searchCircularStationByName(const Station *head, const char *stationName);
void initDefaultCircularRoute(Station **head);
int convertLinearToCircular(const Station *linearHead, Station **circularHead);
int verifyCircularIntegrity(const Station *head);

#endif /* CIRCULAR_DOUBLY_LINKED_LIST_H */
