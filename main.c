#include <stdio.h>

#define BUFFER_MAX                    40
#define BUFFER_ARCHIVE_TIMING_MINUTES 60
#define BUFFER_ARCHIVE_MIN_COUNT      30

#define HOURS_IN_DAY 24
#define MINS_IN_HOUR 60

typedef struct
{
    int h;
    int m;
    int node;
    int queries;
    int latency;
} Event;

int read_event(Event *event);
int is_should_archive(int m_diff, int count);
int delta_minutes(Event *first_event, Event *last_event);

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

        if (is_should_archive(delta_minutes(&buffer[0], &buffer[count]), count))
        {
            count = 0;
        }
    }
}

int read_event(Event *event)
{
    scanf("%d:%d %d %d %d", &event->h, &event->m, &event->node, &event->queries, &event->latency);

    if (event->h >= 24)
        return -1;

    if (event->m >= 60)
        return -1;

    return 0;
}

int is_should_archive(int m_diff, int count)
{
    int are_reqs_met = (m_diff >= BUFFER_ARCHIVE_TIMING_MINUTES && count >= BUFFER_ARCHIVE_MIN_COUNT);
    int is_buffer_full = (count >= BUFFER_MAX);

    return are_reqs_met || is_buffer_full;
}

int delta_minutes(Event *first_event, Event *last_event)
{
    int start_mins = first_event->h * MINS_IN_HOUR + first_event->m;
    int end_mins   = last_event->h * MINS_IN_HOUR + last_event->m;

    int delta_mins = end_mins - start_mins;

    if (delta_mins < 0)
    {
        delta_mins += HOURS_IN_DAY * MINS_IN_HOUR;
    }

    return delta_mins;
}