#include "scheduler.h"
#include "board.h"

typedef struct Task {
    TaskFn fn;
    uint32_t id, period;
    uint64_t delta;
    struct Task *next;
} Task;

static Task slots[SCH_CAPACITY], *head;
static uint64_t origin;
static volatile uint64_t clock_ticks;
static volatile bool ready;
/* Four low bits identify one slot; higher bits change when the slot is reused. */
_Static_assert(SCH_CAPACITY <= 15, "task handle has four slot bits");
static uint32_t generations[SCH_CAPACITY];

static void refresh_head(void) {
    ready = head != NULL && clock_ticks >= origin + head->delta;
}

/* Caller holds the interrupt lock. Equal deadlines keep insertion order. */
static void insert(Task *task, uint64_t due) {
    if (head == NULL) origin = clock_ticks;
    uint64_t gap = due - origin;
    Task **link = &head;
    while (*link != NULL && (*link)->delta <= gap) {
        gap -= (*link)->delta;
        link = &(*link)->next;
    }
    task->next = *link;
    task->delta = gap;
    if (task->next != NULL) task->next->delta -= gap;
    *link = task;
    refresh_head();
}

void SCH_Init(void) {
    uint32_t key = board_irq_save();
    for (unsigned i = 0; i < SCH_CAPACITY; ++i) {
        slots[i] = (Task){0};
        generations[i] = 0;
    }
    head = NULL;
    origin = clock_ticks = 0;
    ready = false;
    board_irq_restore(key);
}

uint32_t SCH_Add_Task(TaskFn fn, uint32_t delay, uint32_t period) {
    if (fn == NULL) return 0;
    uint32_t key = board_irq_save();
    uint32_t id = 0;
    for (unsigned i = 0; i < SCH_CAPACITY; ++i) {
        if (slots[i].fn != NULL) continue;
        id = (++generations[i] << 4) | (i + 1u);
        slots[i] = (Task){.fn = fn, .id = id, .period = period};
        insert(&slots[i], clock_ticks + delay);
        break;
    }
    board_irq_restore(key);
    return id;
}

uint8_t SCH_Delete_Task(uint32_t id) {
    uint32_t key = board_irq_save();
    Task **link = &head;
    while (*link != NULL && (*link)->id != id) link = &(*link)->next;
    Task *task = *link;
    if (task != NULL) {
        *link = task->next;
        if (*link != NULL) (*link)->delta += task->delta;
        *task = (Task){0};
        refresh_head();
    }
    board_irq_restore(key);
    return task != NULL;
}

void SCH_Update(void) {
    ++clock_ticks;
    refresh_head();
}

uint32_t SCH_Now(void) {
    uint32_t key = board_irq_save();
    uint32_t now = (uint32_t)clock_ticks;
    board_irq_restore(key);
    return now;
}

void SCH_Dispatch_Tasks(void) {
    /* Bound one pass even if a callback keeps submitting immediate work. */
    for (unsigned budget = SCH_CAPACITY; budget > 0; --budget) {
        uint32_t key = board_irq_save();
        if (!ready) {
            board_irq_restore(key);
            return;
        }
        Task *task = head;
        TaskFn fn = task->fn;
        origin += task->delta;
        head = task->next;
        if (task->period != 0) {
            uint32_t p = task->period;
            uint64_t next_due = clock_ticks + p - ((clock_ticks - origin) % p);
            insert(task, next_due);
        } else {
            *task = (Task){0};
            refresh_head();
        }
        board_irq_restore(key);
        fn();
    }
}
