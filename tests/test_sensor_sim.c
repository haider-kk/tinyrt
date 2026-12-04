#include <assert.h>
#include <stdio.h>
#include "sensor_sim.h"

static void test_determinism(void)    /* Verifies REQ-05 */
{
    sensor_sim_t sim1;
    sensor_sim_t sim2;
    int32_t v1 = 0;
    int32_t v2 = 0;
    uint32_t i;

    sim_init(&sim1, 42U);
    sim_init(&sim2, 42U);

    for (i = 0U; i < 100U; i++)
    {
        v1 = sim_read_battery(&sim1);
        v2 = sim_read_battery(&sim2);
        assert(v1 == v2); /* Same seed -> same sequence */
    }
    printf("PASS: determinism\n");
}

static void test_stuck_fault(void) /* Verifies REQ-06 */
{
    sensor_sim_t sim;
    int32_t v = 0;
    uint32_t i;

    sim_init(&sim, 10U);
    sim_inject_fault(&sim, FAULT_STUCK);
    
    v = sim_read_battery(&sim); /* Get the initial stuck value */
    for (i = 0U; i < 10U; i++)
    {
        assert(sim_read_battery(&sim) == v); /* Must never change */
    }
    printf("PASS: stuck_fault\n");
}

static void test_spike_fault(void) /* Verifies REQ-06 */
{
    sensor_sim_t sim;
    uint32_t i;
    uint8_t found_spike = 0U;

    sim_init(&sim, 10U);
    sim_inject_fault(&sim, FAULT_SPIKE);
    
    for (i = 0U; i < 40U; i++)
    {
        int32_t v = sim_read_battery(&sim);
        if (v < 0)
        {
            found_spike = 1U;
        }
    }
    assert(found_spike == 1U);
    printf("PASS: spike_fault\n");
}

int main(void)
{
    test_determinism();
    test_stuck_fault();
    test_spike_fault();
    printf("All sensor_sim tests passed.\n");
    return 0;
}