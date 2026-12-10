#ifndef _EVENT_H
#define _EVENT_H

#define HOUR_MAX 23
#define MINUTE_MAX 59
#define NODE_MIN 1
#define NODE_MAX 99
#define CHECKS_MAX 1000
#define RESPONSE_MAX 60000

#define EVENT_FIELD_COUNT 5

typedef struct {
    int hour;
    int minute;
    int node;
    int checks;
    int response;
} Event;

int readEvent(Event *event);
void skipLine();
int isValidEvent(Event event);
void printEvent(Event event);

#endif
