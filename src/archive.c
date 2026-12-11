// Запись в архив и поиск в нём

#include <stdio.h>
#include "archive.h"

// очищает файл архива
int clearArchive() {
    FILE *file;

    file = fopen(ARCHIVE_FILE, "w");
    if (file == NULL) {
        return 0;
    }
    fclose(file);
    return 1;
}

// дописывает записи в архив
int appendArchive(Event events[], int count) {
    FILE *file;
    int i;

    file = fopen(ARCHIVE_FILE, "a");
    if (file == NULL) {
        return 0;
    }

    for (i = 0; i < count; i++) {
        printEvent(file, events[i]);
    }
    fclose(file);
    return 1;
}

// ищет первую запись узла в архиве
int findFirstByNode(int node, Event *found) {
    FILE *file;
    char line[LINE_LENGTH];
    Event event;
    int result;

    file = fopen(ARCHIVE_FILE, "r");
    if (file == NULL) {
        return 0;
    }

    result = 0;
    while (result == 0 && fgets(line, LINE_LENGTH, file) != NULL) {
        if (parseEvent(line, &event) && event.node == node) {
            *found = event;
            result = 1;
        }
    }
    fclose(file);
    return result;
}
