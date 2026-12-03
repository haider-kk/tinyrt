#include <stddef.h>
#include "sensor_sim.h"

/* LCG parameters (Numerical Recipes) */
#define LCG_A (1664525U)
#define LCG_C (1013904223U)

/* Helper: Advance the LCG and return the new value */
static uint32_t lcg_next(uint32_t *seed)
{
    *seed = (LCG_A * (*seed)) + LCG_C;
    return *seed;
}

void sim_init(sensor_sim_t *sim, uint32_t seed)
{
    if (sim != NULL)
    {
        sim->seed = seed;
        sim->tick = 0U;
        sim->fault = FAULT_NONE;
        sim->stuck_value = 0;
        sim->drift_offset = 0;
    }
}

void sim_inject_fault(sensor_sim_t *sim, fault_mode_t mode)
{
    if (sim != NULL)
    {
        sim->fault = mode;
        if ((mode == FAULT_STUCK) || (mode == FAULT_SPIKE))
        {
            /* Capture a baseline value for stuck/spike */
            uint32_t r = lcg_next(&sim->seed);
            sim->stuck_value = (int32_t)(r % 50U) + 50; /* 50..99 */
        }
        else if (mode == FAULT_DRIFT)
        {
            sim->drift_offset = 0;
        }
        else
        {
            /* no extra setup */
        }
    }
}

int32_t sim_read_battery(sensor_sim_t *sim)
{
    int32_t value = 0;

    if (sim != NULL)
    {
        sim->tick = sim->tick + 1U;

        /* Base value: drops 1% every 100 ticks (1 second) */
        value = 100 - (int32_t)(sim->tick / 100U);

        /* Apply fault mode */
        if (sim->fault == FAULT_STUCK)
        {
            value = sim->stuck_value;
        }
        else if (sim->fault == FAULT_SPIKE)
        {
            if ((sim->tick % 20U) == 0U) /* spike every 20 ticks */
            {
                value = -500; /* impossible */
            }
        }
        else if (sim->fault == FAULT_DRIFT)
        {
            sim->drift_offset = sim->drift_offset + 1;
            value = value + sim->drift_offset;
        }
        else
        {
            /* FAULT_NONE or FAULT_TIMEOUT (returns stale/base value) */
            /* Add minor LCG noise ±2 */
            uint32_t noise = lcg_next(&sim->seed) % 5U;
            value = value + (int32_t)noise - 2;
        }
    }
    return value;
}

int32_t sim_read_temp(sensor_sim_t *sim)
{
    int32_t value = 0;

    if (sim != NULL)
    {
        /* Base value: oscillates 40..80 */
        value = 40 + (int32_t)((sim->tick / 10U) % 40U);

        if (sim->fault == FAULT_SPIKE)
        {
            if ((sim->tick % 20U) == 0U)
            {
                value = 999; /* impossible temp */
            }
        }
        else if (sim->fault == FAULT_DRIFT)
        {
            value = value + sim->drift_offset;
        }
        else
        {
            /* FAULT_NONE or others: normal */
        }
    }
    return value;
}