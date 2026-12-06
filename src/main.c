#include <stdio.h>
#include "event.h"
#include "buffer.h"

int main() {
    Event event;
    Event buffer[MAX_EVENTS];
    int messageCount;
    int acceptedCount;
    int rejectedCount;
    int count;
    int archivedCount;

    messageCount = 0;
    acceptedCount = 0;
    rejectedCount = 0;
    count = 0;
    archivedCount = 0;

    printf("Сервис мониторинга API: приём и проверка сообщений.\n");
    printf("Вводите сообщения в формате ЧЧ:ММ node checks response.\n");
    printf("Пример: 10:05 3 12 250 (узел 3, 12 проверок, ответ 250 мс).\n");
    printf("Для завершения введите q.\n");

    while (readEvent(&event)) {
        messageCount++;
        if (isValidEvent(event)) {
            acceptedCount++;
            printf("Сообщение %d: принято -> ", messageCount);
            printEvent(event);
            count = addEvent(buffer, count, event);
            if (shouldArchive(buffer, count)) {
                archiveBuffer(buffer, count);
                archivedCount += count;
                count = 0;
            }
        } else {
            rejectedCount++;
            printf("Сообщение %d: отклонено -> ", messageCount);
            printEvent(event);
        }
    }

    if (count > 0) {
        archiveBuffer(buffer, count);
        archivedCount += count;
        count = 0;
    }

    printf("\nВсего сообщений: %d, принято: %d, отклонено: %d, в архив: %d\n",
           messageCount, acceptedCount, rejectedCount, archivedCount);

    return 0;
}
