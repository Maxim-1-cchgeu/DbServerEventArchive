#ifndef EVENT_H
#define EVENT_H

#define BUFFER_MAX 40

typedef struct
{
    int h;
    int m;
    int node;
    int queries;
    int latency;
} Event;

int read_event(Event *p_event);
int get_mins(const Event *p_event);
int is_should_archive(int m_diff, int count);

int  filter_duplicates(Event *buffer, int count);
int  is_duplicate(const Event *p_event, const Event *buffer, int count);
int  find_event(int node, const Event *buffer, int count);
void sort_events(Event *buffer, int count);
int  write_archive(const Event *buffer, int count);

#endif // EVENT_H