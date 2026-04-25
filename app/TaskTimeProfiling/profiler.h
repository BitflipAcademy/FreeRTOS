#ifndef PROFILER_H
#define PROFILER_H

#include <stdint.h>

#define MAX_TASKS 10

typedef struct {
    uint32_t task_id;
    uint64_t exec_time;
    uint64_t last_start;
} profiler_task_t;

void profiler_init(void);
void profiler_reset(void);

void profiler_task_switch_in(void);
void profiler_task_switch_out(void);

uint64_t profiler_get_task_time(uint32_t task_id);
float profiler_get_cpu_load(void);

#endif