#include <stdint.h>
#include <stdbool.h>
#include "main.h"
#include "task_system_attribute.h"
#include "task_system_interface.h"

#define MAX_EVENTS  16u

static struct {
    uint32_t head;
    uint32_t tail;
    uint32_t count;
    task_system_ev_t queue[MAX_EVENTS];
} queue_task_system;

void init_event_task_system(void)
{
    uint32_t i;

    queue_task_system.head  = 0u;
    queue_task_system.tail  = 0u;
    queue_task_system.count = 0u;

    for (i = 0u; i < MAX_EVENTS; i++)
    {
        queue_task_system.queue[i] = EV_SYS_IDLE;
    }
}

void put_event_task_system(task_system_ev_t event)
{
    // si se llena la cola descartamos el evento nuevo para no pisar los viejos
    if (queue_task_system.count >= MAX_EVENTS)
    {
        return;
    }

    queue_task_system.queue[queue_task_system.head] = event;
    queue_task_system.head = (queue_task_system.head + 1u) % MAX_EVENTS;
    queue_task_system.count++;
}

task_system_ev_t get_event_task_system(void)
{
    task_system_ev_t event;

    if (queue_task_system.count == 0u)
    {
        return EV_SYS_IDLE;
    }

    event = queue_task_system.queue[queue_task_system.tail];
    queue_task_system.tail = (queue_task_system.tail + 1u) % MAX_EVENTS;
    queue_task_system.count--;

    return event;
}

bool any_event_task_system(void)
{
    return (queue_task_system.count > 0u);
}
