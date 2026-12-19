#ifndef TASK_SYSTEM_INTERFACE_H_
#define TASK_SYSTEM_INTERFACE_H_

#ifdef __cplusplus
extern "C" {
#endif

#include <stdbool.h>
#include "task_system_attribute.h"

extern void init_event_task_system(void);
extern void put_event_task_system(task_system_ev_t event);
extern bool any_event_task_system(void);
extern task_system_ev_t get_event_task_system(void);

#ifdef __cplusplus
}
#endif

#endif /* TASK_SYSTEM_INTERFACE_H_ */
