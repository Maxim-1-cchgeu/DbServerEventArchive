#include <stdio.h>

#include "event.h"

int main()
{
    Event buffer[BUFFER_MAX];

    int count           = 0;
    int message_count   = 0;
    int duplicate_count = 0;
    int archive_count   = 0;

    while (1)
    {
        message_count++;

        if (read_event(&buffer[count]) == 1)
        {
            printf(
                "Запись \"%02d:%02d %02d %02d %02d\" была отсеяна из-за некорректных данных\n",
                buffer[count].h,
                buffer[count].m,
                buffer[count].node,
                buffer[count].queries,
                buffer[count].latency
            );
            continue;
        }

        count++;

        if (is_should_archive(buffer, count))
        {
            int non_filtered_count = count;
            count                  = filter_duplicates(buffer, count);
            duplicate_count        = non_filtered_count - count;

            int closest_node_index = find_event(5, buffer, count);
            printf(
                "Запись, наиболее близкая к заданному значению node: %02d:%02d %02d %02d %02d\n",
                buffer[closest_node_index].h,
                buffer[closest_node_index].m,
                buffer[closest_node_index].node,
                buffer[closest_node_index].queries,
                buffer[closest_node_index].latency
            );

            sort_events(buffer, count);

            archive_count = count;
            if (write_archive(buffer, count) == 1)
            {
                printf("Не удалось открыть файл для записи\n");
            }

            printf("Количество полученных записей: %d\n", message_count);
            printf("Количество отброшенных как дубликаты записей: %d\n", duplicate_count);
            printf("Количество записей, попавших в архив: %d\n", archive_count);

            count = 0;
        }
    }
}
