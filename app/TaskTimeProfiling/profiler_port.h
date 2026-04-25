#ifndef PROFILER_PORT_H
#define PROFILER_PORT_H

#include <stdint.h>
#include "FreeRTOS.h"
#include "task.h"

/* High resolution timer */
static inline uint64_t profiler_get_time(void)
{
    return DWT->CYCCNT;  // Cortex-M cycle counter
}

/* Get current task ID */
static inline uint32_t profiler_get_task_id(void)
{
    return (uint32_t)xTaskGetCurrentTaskHandle();
}

#endif