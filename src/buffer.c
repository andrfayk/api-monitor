// Обработка сообщений, удаление дубликатов и архивация буфера

#include <stdio.h>
#include "buffer.h"
#include "archive.h"

// обнуляет буфер и счётчики
void initMonitor(Monitor *monitor) {
    monitor->count = 0;
    monitor->received = 0;
    monitor->accepted = 0;
    monitor->rejected = 0;
    monitor->duplicates = 0;
    monitor->archived = 0;
}

// считает минуты от first до second с учётом полуночи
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

// проверяет, пора ли архивировать буфер
int shouldArchive(Monitor *monitor) {
    int elapsedMinutes;

    if (monitor->count == 0) {
        return 0;
    }
    elapsedMinutes = minutesBetween(monitor->buffer[0], monitor->buffer[monitor->count - 1]);
    if (elapsedMinutes >= ARCHIVE_MINUTES ||
        monitor->count >= MAX_EVENTS * ARCHIVE_PERCENT / FULL_PERCENT) {
        return 1;
    }
    return 0;
}

// проверяет, является ли second дубликатом first
int isDuplicate(Event first, Event second) {
    if (first.node == second.node && first.response == second.response &&
        minutesBetween(first, second) <= DUPLICATE_MINUTES) {
        return 1;
    }
    return 0;
}

// копирует в result записи без дубликатов и возвращает их число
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

// сортирует записи по узлу вставками, не меняя порядок внутри узла
void sortEvents(Event events[], int count) {
    int i;
    int j;
    Event current;

    for (i = 1; i < count; i++) {
        current = events[i];
        j = i - 1;
        while (j >= 0 && events[j].node > current.node) {
            events[j + 1] = events[j];
            j--;
        }
        events[j + 1] = current;
    }
}

// разбирает, проверяет и добавляет сообщение в буфер
void processMessage(Monitor *monitor, char line[]) {
    Event event;
    int code;

    monitor->received++;
    code = ERROR_FORMAT;
    if (parseEvent(line, &event)) {
        code = checkEvent(event);
    }

    if (code == ERROR_NONE) {
        monitor->accepted++;
        printf("Сообщение %d: принято -> ", monitor->received);
        printEvent(stdout, event);
        monitor->buffer[monitor->count] = event;
        monitor->count++;
        if (shouldArchive(monitor)) {
            archiveBuffer(monitor);
        }
    } else {
        monitor->rejected++;
        printf("Сообщение %d: отклонено (", monitor->received);
        printReason(code);
        printf(") -> ");
        if (code == ERROR_FORMAT) {
            printf("%s\n", line);
        } else {
            printEvent(stdout, event);
        }
    }
}

// убирает дубликаты, сортирует и дописывает буфер в архив
void archiveBuffer(Monitor *monitor) {
    Event archive[MAX_EVENTS];
    int archiveCount;
    int duplicateCount;
    int writtenCount;

    if (monitor->count == 0) {
        return;
    }

    archiveCount = removeDuplicates(monitor->buffer, monitor->count, archive);
    duplicateCount = monitor->count - archiveCount;
    sortEvents(archive, archiveCount);

    writtenCount = 0;
    if (appendArchive(archive, archiveCount)) {
        writtenCount = archiveCount;
    } else {
        printf("Не удалось записать партию в файл %s\n", ARCHIVE_FILE);
    }

    monitor->duplicates += duplicateCount;
    monitor->archived += writtenCount;
    printf("Архивация: записей в буфере %d, дубликатов %d, записано в архив %d\n",
           monitor->count, duplicateCount, writtenCount);
    monitor->count = 0;
}
