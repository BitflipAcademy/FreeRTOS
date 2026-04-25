#include "profiler.h"
#include "profiler_port.h"

static profiler_task_t task_table[MAX_TASKS];
static uint32_t task_count = 0;

static uint64_t total_start_time = 0;
static uint64_t idle_time = 0;

/* Internal: find or register task */
static profiler_task_t* get_task(uint32_t id)
{
    for (uint32_t i = 0; i < task_count; i++) {
        if (task_table[i].task_id == id)
            return &task_table[i];
    }

    if (task_count < MAX_TASKS) {
        task_table[task_count].task_id = id;
        task_table[task_count].exec_time = 0;
        task_table[task_count].last_start = 0;
        return &task_table[task_count++];
    }

    return 0; // overflow case
}

void profiler_init(void)
{
    task_count = 0;
    total_start_time = profiler_get_time();
    idle_time = 0;
}

void profiler_reset(void)
{
    profiler_init();
}

/* Called when task is switched IN */
void profiler_task_switch_in(void)
{
    uint32_t id = profiler_get_task_id();
    profiler_task_t* task = get_task(id);

    if (task) {
        task->last_start = profiler_get_time();
    }
}

/* Called when task is switched OUT */
void profiler_task_switch_out(void)
{
    uint32_t id = profiler_get_task_id();
    profiler_task_t* task = get_task(id);

    if (task) {
        uint64_t now = profiler_get_time();
        task->exec_time += (now - task->last_start);
    }
}

/* Get execution time */
uint64_t profiler_get_task_time(uint32_t task_id)
{
    profiler_task_t* task = get_task(task_id);
    return task ? task->exec_time : 0;
}

/* CPU load using idle task */
float profiler_get_cpu_load(void)
{
    uint64_t now = profiler_get_time();
    uint64_t total_time = now - total_start_time;

    uint64_t total_exec = 0;

    for (uint32_t i = 0; i < task_count; i++) {
        total_exec += task_table[i].exec_time;
    }

    if (total_time == 0) return 0;

    return (100.0f * total_exec) / total_time;
}