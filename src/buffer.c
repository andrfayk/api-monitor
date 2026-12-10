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
    int difference;

    firstMinutes = first.hour * MINUTES_PER_HOUR + first.minute;
    secondMinutes = second.hour * MINUTES_PER_HOUR + second.minute;
    difference = secondMinutes - firstMinutes;

    if (difference < 0) {
        difference += MINUTES_PER_DAY;
    }
    return difference;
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

void archiveBuffer(Event buffer[], int count) {
    FILE *file;
    int i;

    file = fopen(ARCHIVE_FILE, "a");
    if (file == NULL) {
        printf("Не удалось открыть файл %s\n", ARCHIVE_FILE);
        return;
    }

    for (i = 0; i < count; i++) {
        fprintf(file, "%02d:%02d %d %d %d\n",
                buffer[i].hour, buffer[i].minute, buffer[i].node,
                buffer[i].checks, buffer[i].response);
    }
    fclose(file);
    printf("Архивация: %d записей -> %s\n", count, ARCHIVE_FILE);
}

int findFirstByNode(char fileName[], int node, Event *found) {
    FILE *file;
    char line[LINE_LENGTH];
    Event event;
    int fieldsRead;
    int result;

    file = fopen(fileName, "r");
    if (file == NULL) {
        return 0;
    }

    result = 0;
    while (result == 0 && fgets(line, LINE_LENGTH, file) != NULL) {
        fieldsRead = sscanf(line, "%d:%d %d %d %d",
                            &event.hour, &event.minute, &event.node,
                            &event.checks, &event.response);
        if (fieldsRead == EVENT_FIELD_COUNT && event.node == node) {
            *found = event;
            result = 1;
        }
    }
    fclose(file);
    return result;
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
    int difference;

    eventA = (const Event *)first;
    eventB = (const Event *)second;

    if (eventA->node < eventB->node) {
        return -1;
    }
    if (eventA->node > eventB->node) {
        return 1;
    }

    difference = minutesBetween(*eventA, *eventB);
    if (difference == 0) {
        return 0;
    }
    if (difference < HALF_DAY_MINUTES) {
        return -1;
    }
    return 1;
}

void sortEvents(Event events[], int count) {
    qsort(events, count, sizeof(Event), compareEvents);
}
