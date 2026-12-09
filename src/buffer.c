#include <stdio.h>
#include <stdlib.h>
#include "buffer.h"

int addEvent(Event buffer[], int count, Event event) {
    if (count < MAX_EVENTS) {
        buffer[count] = event;
        return count + 1;
    }
    return count;
}

int minutesBetween(Event first, Event second) {
    int firstMinutes;
    int secondMinutes;

    firstMinutes = first.hour * MINUTES_PER_HOUR + first.minute;
    secondMinutes = second.hour * MINUTES_PER_HOUR + second.minute;

    return secondMinutes - firstMinutes;
}

int shouldArchive(Event buffer[], int count) {
    if (count == 0) {
        return 0;
    }
    if (minutesBetween(buffer[0], buffer[count - 1]) >= ARCHIVE_MINUTES ||
        count >= MAX_EVENTS * ARCHIVE_PERCENT / 100) {
        return 1;
    }
    return 0;
}

void archiveBuffer(FILE *file, Event buffer[], int count) {
    int i;

    printf("Архивация: %d записей -> %s\n", count, ARCHIVE_FILE);
    for (i = 0; i < count; i++) {
        fprintf(file, "%02d:%02d %d %d %d\n",
                buffer[i].hour, buffer[i].minute, buffer[i].node,
                buffer[i].checks, buffer[i].response);
    }
}

int isDuplicate(Event first, Event second) {
    if (first.node == second.node && first.response == second.response &&
        minutesBetween(first, second) <= DUPLICATE_MINUTES) {
        return 1;
    }
    return 0;
}

int removeDuplicates(Event buffer[], int count, Event result[]) {
    int i;
    int j;
    int resultCount;
    int found;

    resultCount = 0;
    for (i = 0; i < count; i++) {
        found = 0;
        for (j = 0; j < resultCount; j++) {
            if (isDuplicate(result[j], buffer[i])) {
                found = 1;
            }
        }
        if (found == 0) {
            result[resultCount] = buffer[i];
            resultCount++;
        }
    }
    return resultCount;
}

int compareEvents(const void *first, const void *second) {
    const Event *eventA;
    const Event *eventB;
    int minutesA;
    int minutesB;

    eventA = (const Event *)first;
    eventB = (const Event *)second;

    if (eventA->node < eventB->node) {
        return -1;
    }
    if (eventA->node > eventB->node) {
        return 1;
    }

    minutesA = eventA->hour * MINUTES_PER_HOUR + eventA->minute;
    minutesB = eventB->hour * MINUTES_PER_HOUR + eventB->minute;

    if (minutesA < minutesB) {
        return -1;
    }
    if (minutesA > minutesB) {
        return 1;
    }
    return 0;
}

void sortEvents(Event events[], int count) {
    qsort(events, count, sizeof(Event), compareEvents);
}
