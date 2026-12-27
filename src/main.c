#include <stdio.h>
#include <stdlib.h>

#define BUFFER_MAX                 40
#define BUFFER_ARCHIVE_TIMING_MINS 60
#define BUFFER_ARCHIVE_MIN_COUNT   30

#define MINS_IN_HOUR 60

typedef struct
{
    int h;
    int m;
    int node;
    int queries;
    int latency;
} Event;

int  read_event(Event *p_event);
int  is_should_archive(int m_diff, int count);
int  filter_duplicates(Event *buffer, int count);
int  is_duplicate(const Event *p_event, const Event *buffer, int count);
int  find_event(int node, Event *buffer, int count);
void sort_events(Event *buffer, int count);

int main()
{
    Event buffer[BUFFER_MAX];
    int   count = 0;

    while (1)
    {
        int status = read_event(&buffer[count]);
        if (status == 0)
        {
            count++;
        }

        if (is_should_archive(get_mins(&buffer[count]) - get_mins(&buffer[0]), count))
        {
            count = 0;
            filter_duplicates(buffer, count);
            find_event(5, buffer, count);
            sort_events(buffer, count);
        }
    }
}

// Чтение сообщения
int read_event(Event *p_event)
{
    scanf("%d:%d %d %d %d", &p_event->h, &p_event->m, &p_event->node, &p_event->queries, &p_event->latency);

    if (p_event->m >= 60)
        return -1;

    return 0;
}

// Проверка регламента и контроль заполнения буфера
int is_should_archive(int m_diff, int count)
{
    int are_reqs_met   = (m_diff >= BUFFER_ARCHIVE_TIMING_MINS && count >= BUFFER_ARCHIVE_MIN_COUNT);
    int is_buffer_full = (count >= BUFFER_MAX);

    return are_reqs_met || is_buffer_full;
}

// Получение полного времени в минутах
int get_mins(const Event *p_event)
{
    return p_event->h * MINS_IN_HOUR + p_event->m;
}

// Удаление дубликатов
int filter_duplicates(Event *buffer, int count)
{
    Event archiveBuffer[BUFFER_MAX];

    for (int i = 0; i < count; i++)
    {
        if (is_duplicate(&buffer[i], buffer, count))
            continue;

        archiveBuffer[i] = buffer[i];
    }

    buffer = archiveBuffer;
    return 0;
}

// Проверка на дубликат
int is_duplicate(const Event *p_event, const Event *buffer, int count)
{
    for (int i = 0; i < count; i++)
    {
        if (p_event->node != buffer[i].node)
            break;

        if (p_event->queries != buffer[i].queries)
            break;

        if (p_event->latency != buffer[i].latency)
            break;

        return 1;
    }

    return 0;
}

// Поиск наиболее близкого значения node к заданному значению
int find_event(int node, Event *buffer, int count)
{
    int closest_node;
    int closest_node_index;

    for (int i = 0; i < count; i++)
    {
        if (node == buffer[i].node)
            return i;

        if (abs(node - buffer[i].node) < abs(node - closest_node))
            closest_node_index = i;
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
