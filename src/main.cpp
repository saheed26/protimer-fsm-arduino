#include "main.h"
#include "protimer_sm.h"
#include "buttons.h"

/* main Application object */
static protimer_t protimer;

void process_btn_event(void);
void dispatch_time_tick_event(void);

void setup() {
  // put your setup code here, to run once:
  Serial.begin(115200);

  //Initialize buttons
  buttons_init();

  //Iitialise protimer
  protimer_init(&protimer);
}

void loop() {
  // put your main code here, to run repeatedly:

  //1. Read the button status and dispatch btn event
  process_btn_event();
  
  //2. Dispatch the time tick event every 100 ms
  dispatch_time_tick_event();
}

void process_btn_event(void)
{
  protimer_user_event_t ue;
  bool valid_event = true;

  //1. Get btn status
  button_event_t event = buttons_process();
  
  //2. Create and dispatch button (user) event
  switch (event)
  {
    case BTN_EVENT_INC:
      ue.super.sig = INC_TIME;
      break;

    case BTN_EVENT_DEC:
      ue.super.sig = DEC_TIME;
      break;

    case BTN_EVENT_START_PAUSE:
      ue.super.sig = START_PAUSE;
      break;

    case BTN_EVENT_ABORT:
      ue.super.sig = ABRT;
      break;
    
    default:
      valid_event = false;
      break;
  }

  if (valid_event)
  {
    protimer_event_dispatcher(&protimer, &ue.super);
  }
}

void dispatch_time_tick_event(void)
{
  static uint32_t current_time = millis();
  static protimer_time_tick_event_t te;

  if (millis() - current_time >= 100)
  {
    current_time = millis();
    te.super.sig = TIME_TICK;
    if (++te.ss > 10)
      te.ss = 1;

    protimer_event_dispatcher(&protimer, &te.super);
  }
}