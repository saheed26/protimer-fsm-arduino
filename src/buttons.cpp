#include "buttons.h"
#include "main.h"

#define PIN_BUTTON1 2
#define PIN_BUTTON2 3
#define PIN_BUTTON3 4

#define BTN_PAD_VALUE_INC_TIME  4
#define BTN_PAD_VALUE_DEC_TIME  2
#define BTN_PAD_VALUE_ABRT      6
#define BTN_PAD_VALUE_SP        1

typedef enum{
    NOT_PRESSED,
    BOUNCE,
    PRESSED
}button_state_t;

static uint8_t process_button_pad_value(uint8_t btn_pad_value);

void buttons_init()
{
    pinMode(PIN_BUTTON1,INPUT);
    pinMode(PIN_BUTTON2,INPUT);
    pinMode(PIN_BUTTON3,INPUT);
}

//Public API
button_event_t buttons_process(void)
{
    uint8_t b1,b2,b3;
    uint8_t pad;

    b1 = digitalRead(PIN_BUTTON1);
    b2 = digitalRead(PIN_BUTTON2);
    b3 = digitalRead(PIN_BUTTON3);

    pad = (b1 << 2) |
          (b2 << 1) |
           b3;

    pad = process_button_pad_value(pad);

    switch(pad)
    {
        case BTN_PAD_VALUE_INC_TIME:
            return BTN_EVENT_INC;

        case BTN_PAD_VALUE_DEC_TIME:
            return BTN_EVENT_DEC;

        case BTN_PAD_VALUE_SP:
            return BTN_EVENT_START_PAUSE;

        case BTN_PAD_VALUE_ABRT:
            return BTN_EVENT_ABORT;

        default:
            return BTN_EVENT_NONE;
    }
}


//Private debounce FSM
static uint8_t process_button_pad_value(uint8_t btn_pad_value)
{
    static button_state_t state = NOT_PRESSED;
    static uint32_t curr_time = millis();

    switch(state)
    {
        case NOT_PRESSED:

            if(btn_pad_value)
            {
                state = BOUNCE;
                curr_time = millis();
            }
            break;

        case BOUNCE:

            if(millis() - curr_time >= 50)
            {
                if(btn_pad_value)
                {
                    state = PRESSED;
                    return btn_pad_value;
                }
                else
                {
                    state = NOT_PRESSED;
                }
            }
            break;

        case PRESSED:

            if(!btn_pad_value)
            {
                state = BOUNCE;
                curr_time = millis();
            }
            break;
    }

    return 0;
}