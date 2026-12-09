#ifndef _BUFFER_H
#define _BUFFER_H

#include <stdio.h>
#include "event.h"

#define ARCHIVE_FILE "archive.txt"
#define MAX_EVENTS 10
#define ARCHIVE_MINUTES 30
#define DUPLICATE_MINUTES 10
#define ARCHIVE_PERCENT 80
#define MINUTES_PER_HOUR 60

int addEvent(Event buffer[], int count, Event event);
int minutesBetween(Event first, Event second);
int shouldArchive(Event buffer[], int count);
void archiveBuffer(FILE *file, Event buffer[], int count);
int isDuplicate(Event first, Event second);
int removeDuplicates(Event buffer[], int count, Event result[]);
int compareEvents(const void *first, const void *second);
void sortEvents(Event events[], int count);

#endif
