#ifndef _BUFFER_H
#define _BUFFER_H

#include "event.h"

#define MAX_EVENTS 10
#define ARCHIVE_MINUTES 30
#define DUPLICATE_MINUTES 10
#define ARCHIVE_PERCENT 80
#define MINUTES_PER_HOUR 60

int addEvent(Event buffer[], int count, Event event);
int minutesBetween(Event first, Event second);
int shouldArchive(Event buffer[], int count);
void archiveBuffer(Event buffer[], int count);
int isDuplicate(Event first, Event second);
int removeDuplicates(Event buffer[], int count, Event result[]);

#endif
