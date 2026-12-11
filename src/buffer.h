#ifndef _BUFFER_H
#define _BUFFER_H

// Буфер сообщений, счётчики и обработка перед архивацией

#include "event.h"

#define MAX_EVENTS 10
#define ARCHIVE_MINUTES 30
#define DUPLICATE_MINUTES 10
#define ARCHIVE_PERCENT 80
#define FULL_PERCENT 100
#define MINUTES_PER_HOUR 60
#define MINUTES_PER_DAY 1440

typedef struct {
    Event buffer[MAX_EVENTS];
    int count;
    int received;
    int accepted;
    int rejected;
    int duplicates;
    int archived;
} Monitor;

void initMonitor(Monitor *monitor);
int minutesBetween(Event first, Event second);
int shouldArchive(Monitor *monitor);
int isDuplicate(Event first, Event second);
int removeDuplicates(Event buffer[], int count, Event result[]);
void sortEvents(Event events[], int count);
void processMessage(Monitor *monitor, char line[]);
void archiveBuffer(Monitor *monitor);

#endif
