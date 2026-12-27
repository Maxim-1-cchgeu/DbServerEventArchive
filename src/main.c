#include <stdio.h>

#include "event.h"

int main()
{
    Event buffer[BUFFER_MAX];
    int   count = 0;

    while (1)
    {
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

        if (is_should_archive(get_mins(&buffer[count]) - get_mins(&buffer[0]), count))
        {
            count                  = filter_duplicates(buffer, count);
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

            if (write_archive(buffer, count) == 1)
            {
                printf("Не удалось открыть файл для записи\n");
            }

            count = 0;
        }
    }
}
