#include <stdio.h>
#include <stdlib.h>

#include "event.h"

#define MINS_IN_HOUR 60

#define BUFFER_ARCHIVE_TIMING_MINS 60
#define BUFFER_ARCHIVE_MIN_COUNT   30

// Чтение сообщения
int read_event(Event *p_event)
{
    scanf(
        "%2d:%2d %2d %2d %2d",
        &p_event->h,
        &p_event->m,
        &p_event->node,
        &p_event->queries,
        &p_event->latency
    );

    if (p_event->m >= 60)
        return 1;

    return 0;
}

// Получение полного времени в минутах
int get_mins(const Event *p_event)
{
    return p_event->h * MINS_IN_HOUR + p_event->m;
}

// Проверка регламента и контроль заполнения буфера
int is_should_archive(int m_diff, int count)
{
    int are_reqs_met = (m_diff >= BUFFER_ARCHIVE_TIMING_MINS && count >= BUFFER_ARCHIVE_MIN_COUNT);
    int is_buffer_full = (count >= BUFFER_MAX);

    return are_reqs_met || is_buffer_full;
}

// Удаление дубликатов
int filter_duplicates(Event *buffer, int count)
{
    int archive_buffer_length = 0;

    for (int i = 0; i < count; i++)
    {
        if (is_duplicate(&buffer[i], buffer, archive_buffer_length))
            continue;

        buffer[archive_buffer_length] = buffer[i];
        archive_buffer_length++;
    }

    return archive_buffer_length;
}

// Проверка на дубликат
int is_duplicate(const Event *p_event, const Event *buffer, int count)
{
    for (int i = 0; i < count; i++)
    {
        if (p_event->node != buffer[i].node)
            continue;

        if (p_event->queries != buffer[i].queries)
            continue;

        if (p_event->latency != buffer[i].latency)
            continue;

        return 1;
    }

    return 0;
}

// Поиск наиболее близкого значения node к заданному значению
int find_event(int node, const Event *buffer, int count)
{
    int closest_node       = buffer[0].node;
    int closest_node_index = 0;

    for (int i = 1; i < count; i++)
    {
        if (node == buffer[i].node)
            return i;

        if (abs(node - buffer[i].node) < abs(node - closest_node))
        {
            closest_node       = buffer[i].node;
            closest_node_index = i;
        }
    }

    return closest_node_index;
}

// Сортировка вставками
void sort_events(Event *buffer, int count)
{
    for (int i = 0; i < count; i++)
    {
        Event temp = buffer[i];
        int   j    = i - 1;

        while (j >= 0 && get_mins(&buffer[j]) > get_mins(&temp))
        {
            buffer[j + 1] = buffer[j];
            j--;
        }

        buffer[j + 1] = temp;
    }
}

// Запись сообщений из буфера в архив
int write_archive(const Event *buffer, int count)
{
    char file_name[30] = "event_archive.txt";

    FILE *out;
    if ((out = fopen(file_name, "wt")) == NULL)
        return 1;

    for (int i = 0; i < count; i++)
    {
        fprintf(
            out,
            "%02d:%02d %02d %02d %02d\n",
            buffer[i].h,
            buffer[i].m,
            buffer[i].node,
            buffer[i].queries,
            buffer[i].latency
        );
    }

    fclose(out);
    return 0;
}
