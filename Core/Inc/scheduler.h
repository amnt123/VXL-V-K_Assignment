#ifndef CO3009_SCHEDULER_H
#define CO3009_SCHEDULER_H

#include <stdint.h>

#define SCH_CAPACITY 12u
#define TICK_MS 10u
typedef void (*TaskFn)(void);
void SCH_Init(void);
uint32_t SCH_Add_Task(TaskFn fn, uint32_t delay, uint32_t period);
uint8_t SCH_Delete_Task(uint32_t id); /* 1 = deleted, 0 = unknown ID */
void SCH_Update(void);
void SCH_Dispatch_Tasks(void);
uint32_t SCH_Now(void); /* low 32 bits, in ticks */

#endif
