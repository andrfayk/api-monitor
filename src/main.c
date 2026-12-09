#include <stdio.h>
#include "event.h"
#include "buffer.h"

int main() {
    Event event;
    Event buffer[MAX_EVENTS];
    Event archive[MAX_EVENTS];
    FILE *archiveFile;
    int messageCount;
    int acceptedCount;
    int rejectedCount;
    int count;
    int archiveCount;
    int duplicateCount;
    int archivedCount;

    messageCount = 0;
    acceptedCount = 0;
    rejectedCount = 0;
    count = 0;
    duplicateCount = 0;
    archivedCount = 0;

    printf("Сервис мониторинга API: приём и проверка сообщений.\n");
    printf("Вводите сообщения в формате ЧЧ:ММ node checks response.\n");
    printf("Пример: 10:05 3 12 250 (узел 3, 12 проверок, ответ 250 мс).\n");
    printf("Для завершения введите q.\n");

    archiveFile = fopen(ARCHIVE_FILE, "w");
    if (archiveFile == NULL) {
        printf("Не удалось открыть файл %s\n", ARCHIVE_FILE);
        return 1;
    }

    while (readEvent(&event)) {
        messageCount++;
        if (isValidEvent(event)) {
            acceptedCount++;
            printf("Сообщение %d: принято -> ", messageCount);
            printEvent(event);
            count = addEvent(buffer, count, event);
            if (shouldArchive(buffer, count)) {
                archiveCount = removeDuplicates(buffer, count, archive);
                duplicateCount += count - archiveCount;
                sortEvents(archive, archiveCount);
                archiveBuffer(archiveFile, archive, archiveCount);
                archivedCount += archiveCount;
                count = 0;
            }
        } else {
            rejectedCount++;
            printf("Сообщение %d: отклонено -> ", messageCount);
            printEvent(event);
        }
    }

    if (count > 0) {
        archiveCount = removeDuplicates(buffer, count, archive);
        duplicateCount += count - archiveCount;
        sortEvents(archive, archiveCount);
        archiveBuffer(archiveFile, archive, archiveCount);
        archivedCount += archiveCount;
        count = 0;
    }

    printf("\nВсего сообщений: %d, принято: %d, отклонено: %d, дубликатов: %d, в архив: %d\n",
           messageCount, acceptedCount, rejectedCount, duplicateCount, archivedCount);

    fclose(archiveFile);
    printf("Архив сохранён в файл %s\n", ARCHIVE_FILE);

    return 0;
}
