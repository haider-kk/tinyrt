#include <stddef.h>
#include "sensor_sim.h"

#define LCG_A (1664525U)
#define LCG_C (1013904223U)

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
            uint32_t r = lcg_next(&sim->seed);
            /* Mask to 0-63 (safe for int32_t), then modulo 50 */
            uint32_t safe_r = r & 0x3FU; 
            sim->stuck_value = (int32_t)safe_r + 50; 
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

        /* Fix 10.8: cast the unsigned tick to int32_t before dividing */
        value = 100 - (int32_t)(sim->tick) / 100;

        if (sim->fault == FAULT_STUCK)
        {
            value = sim->stuck_value;
        }
        else if (sim->fault == FAULT_SPIKE)
        {
            if ((sim->tick % 20U) == 0U)
            {
                value = -500;
            }
        }
        else if (sim->fault == FAULT_DRIFT)
        {
            sim->drift_offset = sim->drift_offset + 1;
            value = value + sim->drift_offset;
        }
        else
        {
            uint32_t noise = lcg_next(&sim->seed) % 5U;
            value = value + (int32_t)noise - 2;
        }
    }
    return value;
}

int32_t sim_read_temp(const sensor_sim_t *sim)
{
    int32_t value = 0;

    if (sim != NULL)
    {
        /* Fix 10.8: cast tick before math */
        uint32_t base_calc = (sim->tick / 10U) % 40U;
        value = 40 + (int32_t)base_calc;

        if (sim->fault == FAULT_SPIKE)
        {
            if ((sim->tick % 20U) == 0U)
            {
                value = 999;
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