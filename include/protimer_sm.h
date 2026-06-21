#ifndef PROTIMER_SM_H
#define PROTIMER_SM_H

#include "main.h"


/* Event status*/
typedef enum
{
    EVENT_HANDLED,
    EVENT_TRANSITION,
    EVENT_IGNORED
} event_status_t;

/* Signals used in the app */
typedef enum 
{
    /* Usr generated signals */
    INC_TIME,
    DEC_TIME,
    TIME_TICK,
    START_PAUSE,
    ABRT,
    /* Internal activity signals */
    ENTRY,
    EXIT
} protimer_signal_t;

struct protimer_t;
struct event_t;

//typedef  event_status_t (*protimer_state_t)(struct protimer_tag  *const , struct event_tag const *const);

typedef event_status_t (*protimer_state_t)(struct protimer_t *, struct event_t *);

/* Events*/
struct protimer_t
{
    uint32_t curr_time;
    uint32_t elapsed_time;
    uint32_t prod_time;
    protimer_state_t active_state;
};

struct event_t
{
    uint8_t sig;
};

typedef struct
{
    event_t super;
} protimer_user_event_t;

typedef struct
{
    event_t super;
    uint8_t ss;
} protimer_time_tick_event_t;

/* Event Dispatcher */
void protimer_event_dispatcher(protimer_t *mobj, event_t *e);

void protimer_init(protimer_t *mobj);


#endif /* PROTIMER_SM_H */