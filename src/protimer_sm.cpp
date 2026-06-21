#include "protimer_sm.h"
#include "display.h"

static void do_beep(void);

static event_status_t protimer_state_handler_IDLE(protimer_t *mobj, event_t *e);
static event_status_t protimer_state_handler_TIME_SET(protimer_t *mobj, event_t *e);
static event_status_t protimer_state_handler_COUNTDOWN(protimer_t *mobj, event_t *e);
static event_status_t protimer_state_handler_PAUSE(protimer_t *mobj, event_t *e);
static event_status_t protimer_state_handler_STAT(protimer_t *mobj, event_t *e);


#define IDLE &protimer_state_handler_IDLE
#define TIME_SET &protimer_state_handler_TIME_SET
#define COUNTDOWN &protimer_state_handler_COUNTDOWN
#define PAUSE &protimer_state_handler_PAUSE
#define STAT &protimer_state_handler_STAT

void protimer_init(protimer_t *mobj)
{
    mobj->prod_time = 0;
    mobj->active_state = IDLE;
    event_t ee;
    ee.sig = ENTRY;
    (*mobj->active_state)(mobj, &ee);   //Jump to the IDLE handler
}

static event_status_t protimer_state_handler_IDLE(protimer_t *mobj, event_t *e)
{
    switch(e->sig)
    {
        case ENTRY:
        {
            mobj->curr_time = 0;
            mobj->elapsed_time = 0;
            display_time(0);
            display_message("Set", 0, 0);
            display_message("Time", 0, 1);
            return EVENT_HANDLED;
        }
        case EXIT:
        {
            display_clear();
            return EVENT_HANDLED;
        }
        case INC_TIME:
        {
            mobj->curr_time += 60;
            mobj->active_state = TIME_SET;
            return EVENT_TRANSITION;
        }
        case START_PAUSE:
        {
            mobj->active_state = STAT;
            return EVENT_TRANSITION;
        }
        case TIME_TICK:
        {
            if(((protimer_time_tick_event_t *)e)->ss == 5) 
            {
                do_beep();
                return EVENT_HANDLED;
            }
                
            return EVENT_IGNORED;
        }
    }

    return EVENT_IGNORED;
}

static event_status_t protimer_state_handler_TIME_SET(protimer_t *mobj, event_t *e)
{
    switch(e->sig)
    {
        case ENTRY:
        {
            display_time(mobj->curr_time);
            return EVENT_HANDLED;
        }
        case EXIT:
        {
            display_clear();
            return EVENT_HANDLED;
        }
        case INC_TIME:
        {
            mobj->curr_time += 60;
            display_time(mobj->curr_time);
            return EVENT_HANDLED;
        }
        case DEC_TIME:
        {
            if(mobj->curr_time >= 60)
            {
                mobj->curr_time -= 60;
                display_time(mobj->curr_time);
                return EVENT_HANDLED;
            }
            return EVENT_IGNORED;
        }
        case ABRT:
        {
            mobj->active_state = IDLE;
            return EVENT_TRANSITION;
        }
        case START_PAUSE:
        {
            if (mobj->curr_time >= 60)
            {
                mobj->active_state = COUNTDOWN;
                return EVENT_TRANSITION; 
            }
            return EVENT_IGNORED;
        }
    }

    return EVENT_IGNORED;
}

static event_status_t protimer_state_handler_COUNTDOWN(protimer_t *mobj, event_t *e)
{
    switch(e->sig)
    {
        case EXIT:
        {
            mobj->prod_time += mobj->elapsed_time;
            mobj->elapsed_time = 0;
            return EVENT_HANDLED;
        }
        case TIME_TICK:
        {
            if (((protimer_time_tick_event_t *)e)->ss == 10)
            {
                --mobj->curr_time;
                ++mobj->elapsed_time;
                display_time(mobj->curr_time);

                if(!mobj->curr_time)
                {
                    mobj->active_state = IDLE;
                    return EVENT_TRANSITION;
                }
                return EVENT_HANDLED;
            }
            return EVENT_IGNORED;
        }
        case START_PAUSE:
        {
            mobj->active_state = PAUSE;
            return EVENT_TRANSITION;
        }
        case ABRT:
        {
            mobj->active_state = IDLE;
            return EVENT_TRANSITION;
        }
    }

    return EVENT_IGNORED;
}

static event_status_t protimer_state_handler_PAUSE(protimer_t *mobj, event_t *e)
{
    switch(e->sig)
    {
        case ENTRY:
        {
            display_message("paused", 5, 1);
            return EVENT_HANDLED;
        }
        case EXIT:
        {
            display_clear();
            return EVENT_HANDLED;
        }
        case START_PAUSE:
        {
            mobj->active_state = COUNTDOWN;
            return EVENT_TRANSITION;
        }
        case ABRT:
        {
            mobj->active_state = IDLE;
            return EVENT_TRANSITION;
        }
        case INC_TIME:
        {
            mobj->curr_time += 60;
            mobj->active_state = TIME_SET;
            return EVENT_TRANSITION;
        }
        case DEC_TIME:
        {
            if(mobj->curr_time >= 60)
            {
            mobj->curr_time -= 60;
            mobj->active_state = TIME_SET;
            return EVENT_TRANSITION;
            }
            return EVENT_IGNORED;
        }
    }

    return EVENT_IGNORED;
}

static event_status_t protimer_state_handler_STAT(protimer_t *mobj, event_t *e)
{
    switch(e->sig)
    {
        case ENTRY:
        {
            display_time(mobj->prod_time);
            display_message("productive time", 1,1);
            return EVENT_HANDLED;
        }
        case EXIT:
        {
            display_clear();
            return EVENT_HANDLED;
        }
        case TIME_TICK:
        {
            if (((protimer_time_tick_event_t *)e)->ss == 10)
            {
                mobj->active_state = IDLE;
                return EVENT_TRANSITION;
            }
            return EVENT_IGNORED;
        }
    }

    return EVENT_IGNORED;
}


//Event Dispatcher
void protimer_event_dispatcher(protimer_t *mobj, event_t *e)
{
    protimer_state_t source, target;
    source = mobj->active_state;
    event_status_t status = (*source)(mobj, e);

    if (status == EVENT_TRANSITION)
    {
        target = mobj->active_state;

        event_t ee;
        //1. Run the exit action of the source state
        ee.sig = EXIT;
        (*source)(mobj, &ee);

        //2. Run the entry action of the target state
        ee.sig = ENTRY;
        (*target)(mobj, &ee);
    }
}

static void do_beep(void){
    tone(PIN_BUZZER, 4000, 25);
}
