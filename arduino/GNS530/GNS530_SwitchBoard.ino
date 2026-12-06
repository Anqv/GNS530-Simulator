// These define's must be placed at the beginning before #include "TimerInterrupt.h"
// _TIMERINTERRUPT_LOGLEVEL_ from 0 to 4
// Don't define _TIMERINTERRUPT_LOGLEVEL_ > 0. Only for special ISR debugging only. Can hang the system.
#define TIMER_INTERRUPT_DEBUG         2
#define _TIMERINTERRUPT_LOGLEVEL_     0

#define USE_TIMER_1     true
#warning Using Timer1

#define C_BUTTONDELAY 300

// To be included only in main(), .ino with setup() to avoid `Multiple Definitions` Linker Error
#include "TimerInterrupt.h"

#include <Arduino.h>
#include <backlight.h>
#include <RotaryEncoder.h>
#include <string.h>
#include <stdio.h>
#include <Button.h>
//#include <si_message_port.hpp>
#include "Adafruit_TLC59711.h"
#include "AirManagerMessage.h"
#include "dualRotaryEncoder.h"
#include "MyButton.h"
#include "timerSetup.h"
unsigned int outputPin  = 8;
unsigned int outputPin1 = 8;


// How many boards do you have chained?
#define NUM_TLC59711 1
#define data   38
#define clock  39

Adafruit_TLC59711 tlc = Adafruit_TLC59711(NUM_TLC59711, clock, data);
#define c_BackLightIntens 32

// A pointer to the dynamic created rotary encoder and buttons instance.
// This will be done in setup()
dualRotaryEncoder *comnavKnob = nullptr;
dualRotaryEncoder *gpsKnob = nullptr;
dualRotaryEncoder *volComKnob = nullptr;
dualRotaryEncoder *volNavKnob = nullptr;
myButton *buttons = nullptr;

//Backlight 
backlight backlight(c_BackLightIntens, tlc, NUM_TLC59711);

// SiMessagePort* messagePort;
// extern void message_callback(uint16_t message_id, struct SiMessagePortPayload* payload);
extern void initMessagePort();
extern void messageTick();


void TimerHandler1(unsigned int outputPin = LED_BUILTIN)
{
  messageTick();

  comnavKnob->tick(); // just call tick() to check the state.
  gpsKnob->tick(); // just call tick() to check the state.
  volComKnob->tick(); // just call tick() to check the state.
  volNavKnob->tick(); // just call tick() to check the state.
  buttons->tick();

#if (TIMER_INTERRUPT_DEBUG > 1)
  //Serial.print("ITimer1 called, millis() = "); Serial.println(millis());
#endif

}


void setup()
{
  initMessagePort();

  backlight.testSingleLED();

  comnavKnob = new dualRotaryEncoder(COM_NAV_INNER_PIN_A, COM_NAV_INNER_PIN_B, COM_NAV_OUTER_PIN_A, COM_NAV_OUTER_PIN_B, COM_NAV_SW_PIN, C_BUTTONDELAY, FREQ_CHANGE_CODE_INNER, FREQ_CHANGE_CODE_OUTER, FREQ_SWITCH_CODE);
  gpsKnob = new dualRotaryEncoder(GPS_INNER_PIN_A, GPS_INNER_PIN_B, GPS_OUTER_PIN_A, GPS_OUTER_PIN_B, GPS_SW_PIN, C_BUTTONDELAY, GPS_CHANGE_CODE_INNER, GPS_CHANGE_CODE_OUTER, GPS_SWITCH_CODE);
  volComKnob = new dualRotaryEncoder(VOL_COM_A, VOL_COM_B, VOL_COM_SW, C_BUTTONDELAY, VOL_COM_CODE, VOL_COM_SW_CODE);
  volNavKnob = new dualRotaryEncoder(VOL_NAV_A, VOL_NAV_B, VOL_NAV_SW, C_BUTTONDELAY, VOL_NAV_CODE, VOL_NAV_SW_CODE);

	SendDebugMessage("Start buttons"); 
  buttons = new myButton(C_BUTTONDELAY);
	SendDebugMessage("Done buttons"); 

  // register interrupt routine
  // Timer0 is used for micros(), millis(), delay(), etc and can't be used
  // Select Timer 1-2 for UNO, 0-5 for MEGA
  // Timer 2 is 8-bit timer, only for higher frequency

  ITimer1.init();

  if (ITimer1.attachInterruptInterval(TIMER1_INTERVAL_MS, TimerHandler1, outputPin1, TIMER1_DURATION_MS))
  {
//    Serial.print(F("Starting  ITimer1 OK, millis() = ")); Serial.println(millis());
  }

//	Serial.begin(115200);
//	while (!Serial) { }; // for Leos

} // setup()


void loop()
{
/*
  comnavKnob->tick(); // just call tick() to check the state.
  gpsKnob->tick(); // just call tick() to check the state.
  volComKnob->tick(); // just call tick() to check the state.
  volNavKnob->tick(); // just call tick() to check the state.
  buttons->tick();
*/
//  buttons->printList(12);
/*
  for (int i=0; i < 14; i++) {
    delay(1000);
    buttons->printList(i);
  }
*/

} // loop ()

// The End
