#include <stdio.h>

typedef struct
{
    int h;
    int m;
    int node;
    int queries;
    int latency;
} Event;

int read_event(Event *event);

int main()
{
    Event event;
    int status = read_event(&event);

    printf("%d", status);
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