#ifndef FSM_H
#define FSM_H

#include <stdint.h>

typedef enum
{
    STATE_IDLE = 0,
    STATE_ARMED,
    STATE_RUNNING,
    STATE_FAILSAFE,
    STATE_INVALID
} fsm_state_t;

typedef enum
{
    EV_ARM = 0,
    EV_START,
    EV_DISARM,
    EV_STOP,
    EV_FAULT,
    EV_RESET,
    EV_INVALID
} fsm_event_t;

fsm_state_t fsm_next(fsm_state_t state, fsm_event_t event);
const char *fsm_state_name(fsm_state_t state);
const char *fsm_event_name(fsm_event_t event);

#endif