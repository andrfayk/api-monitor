#include <stdio.h>
#include "event.h"

int readEvent(Event *event) {
    int fieldsRead;

    fieldsRead = scanf("%d:%d %d %d %d",
                       &event->hour, &event->minute, &event->node,
                       &event->checks, &event->response);

    return fieldsRead == EVENT_FIELD_COUNT;
}

void skipLine() {
    int symbol;

    symbol = getchar();
    while (symbol != '\n' && symbol != EOF) {
        symbol = getchar();
    }
}

int isValidEvent(Event event) {
    if (event.hour < 0 || event.hour > HOUR_MAX) {
        return 0;
    }
    if (event.minute < 0 || event.minute > MINUTE_MAX) {
        return 0;
    }
    if (event.node < NODE_MIN || event.node > NODE_MAX) {
        return 0;
    }
    if (event.checks < 0 || event.checks > CHECKS_MAX) {
        return 0;
    }
    if (event.response < 0 || event.response > RESPONSE_MAX) {
        return 0;
    }
    return 1;
}

void printEvent(Event event) {
    printf("%02d:%02d %d %d %d\n",
           event.hour, event.minute, event.node, event.checks, event.response);
}
