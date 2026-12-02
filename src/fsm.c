#include <stddef.h>
#include "fsm.h"

fsm_state_t fsm_next(fsm_state_t state, fsm_event_t event)
{
    fsm_state_t next = STATE_FAILSAFE;   /* defensive default */

    /* Highest-priority transition: fault from ANY state → FAILSAFE. */
    if (event == EV_FAULT)
    {
        next = STATE_FAILSAFE;
    }
    else if (event == EV_INVALID)
    {
        next = STATE_FAILSAFE;
    }
    else
    {
        switch (state)
        {
            case STATE_IDLE:
                if (event == EV_ARM)
                {
                    next = STATE_ARMED;
                }
                else
                {
                    next = STATE_FAILSAFE;
                }
                break;

            case STATE_ARMED:
                if (event == EV_START)
                {
                    next = STATE_RUNNING;
                }
                else if (event == EV_DISARM)
                {
                    next = STATE_IDLE;
                }
                else
                {
                    next = STATE_FAILSAFE;
                }
                break;

            case STATE_RUNNING:
                if (event == EV_STOP)
                {
                    next = STATE_IDLE;
                }
                else
                {
                    next = STATE_FAILSAFE;
                }
                break;

            case STATE_FAILSAFE:
                if (event == EV_RESET)
                {
                    next = STATE_IDLE;
                }
                else
                {
                    next = STATE_FAILSAFE;
                }
                break;

            case STATE_INVALID:
            default:
                next = STATE_FAILSAFE;
                break;
        }
    }
    return next;
}

const char *fsm_state_name(fsm_state_t state)
{
    const char *name = "UNKNOWN";

    switch (state)
    {
        case STATE_IDLE:     name = "IDLE";     break;
        case STATE_ARMED:    name = "ARMED";    break;
        case STATE_RUNNING:  name = "RUNNING";  break;
        case STATE_FAILSAFE: name = "FAILSAFE"; break;
        default:             name = "INVALID";  break;
    }
    return name;
}

const char *fsm_event_name(fsm_event_t event)
{
    const char *name = "UNKNOWN";

    switch (event)
    {
        case EV_ARM:    name = "EV_ARM";     break;
        case EV_START:  name = "EV_START";   break;
        case EV_DISARM: name = "EV_DISARM";  break;
        case EV_STOP:   name = "EV_STOP";    break;
        case EV_FAULT:  name = "EV_FAULT";   break;
        case EV_RESET:  name = "EV_RESET";   break;
        default:        name = "EV_INVALID"; break;
    }
    return name;
}