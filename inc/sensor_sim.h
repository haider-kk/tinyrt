#ifndef SENSOR_SIM_H
#define SENSOR_SIM_H

#include <stdint.h>

typedef enum
{
    FAULT_NONE = 0,
    FAULT_STUCK,
    FAULT_SPIKE,
    FAULT_DRIFT,
    FAULT_TIMEOUT
} fault_mode_t;

typedef struct
{
    uint32_t     seed;
    uint32_t     tick;
    fault_mode_t fault;
    int32_t      stuck_value;
    int32_t      drift_offset;
} sensor_sim_t;

void    sim_init(sensor_sim_t *sim, uint32_t seed);
void    sim_inject_fault(sensor_sim_t *sim, fault_mode_t mode);
int32_t sim_read_battery(sensor_sim_t *sim);
int32_t sim_read_temp(const sensor_sim_t *sim);

#endif