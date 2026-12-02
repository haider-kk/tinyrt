#include <assert.h>
#include <stdio.h>
#include "fsm.h"

typedef struct
{
    fsm_state_t in_state;
    fsm_event_t in_event;
    fsm_state_t expected;
} fsm_case_t;

static void test_all_transitions(void) /* Verifies REQ-09, REQ-10, REQ-11 */
{
    static const fsm_case_t cases[] = {
        { STATE_IDLE,     EV_ARM,    STATE_ARMED    },
        { STATE_IDLE,     EV_START,  STATE_FAILSAFE },
        { STATE_IDLE,     EV_DISARM, STATE_FAILSAFE },
        { STATE_IDLE,     EV_STOP,   STATE_FAILSAFE },
        { STATE_IDLE,     EV_FAULT,  STATE_FAILSAFE },
        { STATE_IDLE,     EV_RESET,  STATE_FAILSAFE },

        { STATE_ARMED,    EV_ARM,    STATE_FAILSAFE },
        { STATE_ARMED,    EV_START,  STATE_RUNNING  },
        { STATE_ARMED,    EV_DISARM, STATE_IDLE     },
        { STATE_ARMED,    EV_STOP,   STATE_FAILSAFE },
        { STATE_ARMED,    EV_FAULT,  STATE_FAILSAFE },
        { STATE_ARMED,    EV_RESET,  STATE_FAILSAFE },

        { STATE_RUNNING,  EV_ARM,    STATE_FAILSAFE },
        { STATE_RUNNING,  EV_START,  STATE_FAILSAFE },
        { STATE_RUNNING,  EV_DISARM, STATE_FAILSAFE },
        { STATE_RUNNING,  EV_STOP,   STATE_IDLE     },
        { STATE_RUNNING,  EV_FAULT,  STATE_FAILSAFE },
        { STATE_RUNNING,  EV_RESET,  STATE_FAILSAFE },

        { STATE_FAILSAFE, EV_ARM,    STATE_FAILSAFE },
        { STATE_FAILSAFE, EV_START,  STATE_FAILSAFE },
        { STATE_FAILSAFE, EV_DISARM, STATE_FAILSAFE },
        { STATE_FAILSAFE, EV_STOP,   STATE_FAILSAFE },
        { STATE_FAILSAFE, EV_FAULT,  STATE_FAILSAFE },
        { STATE_FAILSAFE, EV_RESET,  STATE_IDLE     }
    };
    uint32_t i;

    for (i = 0U; i < (uint32_t)(sizeof(cases) / sizeof(cases[0])); i++)
    {
        assert(fsm_next(cases[i].in_state, cases[i].in_event) == cases[i].expected);
    }
    printf("PASS: all_transitions\n");
}

static void test_invalid_inputs(void) /* Verifies REQ-11 */
{
    assert(fsm_next(STATE_INVALID, EV_ARM) == STATE_FAILSAFE);
    assert(fsm_next(STATE_IDLE, EV_INVALID) == STATE_FAILSAFE);
    assert(fsm_next(STATE_FAILSAFE, EV_INVALID) == STATE_FAILSAFE);
    printf("PASS: invalid_inputs\n");
}

static void test_names(void)
{
    assert(fsm_state_name(STATE_RUNNING)[0] == 'R');
    assert(fsm_event_name(EV_FAULT)[0] == 'E');
    assert(fsm_state_name(STATE_INVALID)[0] == 'I');
    assert(fsm_event_name(EV_INVALID)[0] == 'E');
    printf("PASS: names\n");
}

int main(void)
{
    test_all_transitions();
    test_invalid_inputs();
    test_names();
    printf("All fsm tests passed.\n");
    return 0;
}