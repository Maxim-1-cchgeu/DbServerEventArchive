#include <stdio.h>
#include <stdlib.h>

#include "event.h"

#define MINS_IN_HOUR 60

#define BUFFER_ARCHIVE_TIMING_MINS 60
#define BUFFER_ARCHIVE_MIN_COUNT   30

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

int get_mins(const Event *p_event)
{
    return p_event->h * MINS_IN_HOUR + p_event->m;
}

int is_should_archive(Event *events, int count)
{
    int m_diff       = get_mins(&events[count]) - get_mins(&events[0]);
    
    int are_reqs_met = (m_diff >= BUFFER_ARCHIVE_TIMING_MINS && count >= BUFFER_ARCHIVE_MIN_COUNT);
    int is_buffer_full = (count >= BUFFER_MAX);

    return are_reqs_met || is_buffer_full;
}

int filter_duplicates(Event *events, int count)
{
    int filtered_events_count = 0;

    for (int i = 0; i < count; i++)
    {
        if (is_duplicate(&events[i], events, filtered_events_count))
            continue;

        events[filtered_events_count] = events[i];
        filtered_events_count++;
    }

    return filtered_events_count;
}

int is_duplicate(const Event *p_event, const Event *events, int count)
{
    for (int i = 0; i < count; i++)
    {
        if (p_event->node != events[i].node)
            continue;

        if (p_event->queries != events[i].queries)
            continue;

        if (p_event->latency != events[i].latency)
            continue;

        return 1;
    }

    return 0;
}

int find_event(int node, const Event *events, int count)
{
    int closest_node       = events[0].node;
    int closest_node_index = 0;

    for (int i = 1; i < count; i++)
    {
        if (node == events[i].node)
            return i;

        if (abs(node - events[i].node) < abs(node - closest_node))
        {
            closest_node       = events[i].node;
            closest_node_index = i;
        }
    }

    return closest_node_index;
}

void sort_events(Event *events, int count)
{
    for (int i = 0; i < count; i++)
    {
        Event temp = events[i];
        int   j    = i - 1;

        while (j >= 0 && get_mins(&events[j]) > get_mins(&temp))
        {
            events[j + 1] = events[j];
            j--;
        }

        events[j + 1] = temp;
    }
}

int write_archive(const Event *events, int count)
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
            events[i].h,
            events[i].m,
            events[i].node,
            events[i].queries,
            events[i].latency
        );
    }

    fclose(out);
    return 0;
}
