#ifndef _ARCHIVE_H
#define _ARCHIVE_H

// Работа с файлом архива

#include "event.h"

#define ARCHIVE_FILE "archive.txt"
#define LINE_LENGTH 100

int clearArchive();
int appendArchive(Event events[], int count);
int findFirstByNode(int node, Event *found);

#endif
