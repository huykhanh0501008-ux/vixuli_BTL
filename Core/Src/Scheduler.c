#include "Scheduler.h"
#include "main.h"


static sTask    SCH_tasks_G[SCH_MAX_TASKS];
static uint8_t  SCH_count   = 0;
static uint32_t SCH_next_id = 1;


static inline uint32_t irq_save(void)          { uint32_t p = __get_PRIMASK(); __disable_irq(); return p; }
static inline void     irq_restore(uint32_t p) { if (!p) __enable_irq(); }

void SCH_Init(void)
{
    uint32_t p = irq_save();
    SCH_count   = 0;
    SCH_next_id = 1;
    irq_restore(p);
}


static uint32_t sch_insert(void (*f)(void), uint32_t delay, uint32_t period, uint32_t id)
{
    if (f == 0 || SCH_count >= SCH_MAX_TASKS) return NO_TASK_ID;


    uint32_t remain = delay;
    uint8_t  pos    = 0;
    while (pos < SCH_count && remain >= SCH_tasks_G[pos].Delay) {
        remain -= SCH_tasks_G[pos].Delay;
        pos++;
    }


    for (uint8_t i = SCH_count; i > pos; i--) SCH_tasks_G[i] = SCH_tasks_G[i - 1];


    SCH_tasks_G[pos].pTask  = f;
    SCH_tasks_G[pos].Delay  = remain;
    SCH_tasks_G[pos].Period = period;
    SCH_tasks_G[pos].TaskID = id;
    SCH_tasks_G[pos].RunMe  = (pos == 0 && remain == 0) ? 1 : 0;

    if (pos < SCH_count) SCH_tasks_G[pos + 1].Delay -= remain;

    SCH_count++;
    return id;
}

uint32_t SCH_Add_Task(void (*pFunc)(void), uint32_t DELAY, uint32_t PERIOD)
{
    uint32_t p  = irq_save();
    uint32_t id = sch_insert(pFunc, DELAY, PERIOD, SCH_next_id);
    if (id != NO_TASK_ID) SCH_next_id++;
    irq_restore(p);
    return id;
}

uint8_t SCH_Delete_Task(uint32_t taskID)
{
    uint8_t ok = 0;
    uint32_t p = irq_save();
    for (uint8_t i = 0; i < SCH_count; i++) {
        if (SCH_tasks_G[i].TaskID == taskID) {

            if (i + 1 < SCH_count) SCH_tasks_G[i + 1].Delay += SCH_tasks_G[i].Delay;
            for (uint8_t j = i; j + 1 < SCH_count; j++) SCH_tasks_G[j] = SCH_tasks_G[j + 1];
            SCH_count--;
            if (i == 0 && SCH_count > 0) SCH_tasks_G[0].RunMe = (SCH_tasks_G[0].Delay == 0) ? 1 : 0;
            ok = 1;
            break;
        }
    }
    irq_restore(p);
    return ok;
}


void SCH_Update(void)
{
    if (SCH_count == 0) return;
    if (SCH_tasks_G[0].Delay > 0) SCH_tasks_G[0].Delay--;
    if (SCH_tasks_G[0].Delay == 0) SCH_tasks_G[0].RunMe = 1;
}

void SCH_Dispatch_Tasks(void)
{
    while (1) {
        uint32_t p = irq_save();
        if (SCH_count == 0 || !SCH_tasks_G[0].RunMe) { irq_restore(p); return; }

        sTask t = SCH_tasks_G[0];
        for (uint8_t j = 0; j + 1 < SCH_count; j++) SCH_tasks_G[j] = SCH_tasks_G[j + 1];
        SCH_count--;
        if (SCH_count > 0 && SCH_tasks_G[0].Delay == 0) SCH_tasks_G[0].RunMe = 1;

        if (t.Period > 0)
            sch_insert(t.pTask, t.Period, t.Period, t.TaskID);
        irq_restore(p);

        t.pTask();
    }
}

uint8_t SCH_Get_Task_Count(void) { return SCH_count; }
