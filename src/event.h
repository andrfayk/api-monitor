#ifndef _EVENT_H
#define _EVENT_H

// Запись о проверке узла и функции для работы с ней

#include <stdio.h>

#define HOUR_MIN 0
#define HOUR_MAX 23
#define MINUTE_MIN 0
#define MINUTE_MAX 59
#define NODE_MIN 1
#define NODE_MAX 99
#define CHECKS_MIN 0
#define CHECKS_MAX 1000
#define RESPONSE_MIN 0
#define RESPONSE_MAX 60000

#define EVENT_FIELD_COUNT 5

#define ERROR_NONE 0
#define ERROR_HOUR 1
#define ERROR_MINUTE 2
#define ERROR_NODE 3
#define ERROR_CHECKS 4
#define ERROR_RESPONSE 5
#define ERROR_FORMAT 6

typedef struct {
    int hour;
    int minute;
    int node;
    int checks;
    int response;
} Event;

int parseEvent(char line[], Event *event);
int checkEvent(Event event);
void printReason(int code);
void printEvent(FILE *stream, Event event);

#endif
