#include "dualRotaryEncoder.h"
#include "AirManagerMessage.h"

dualRotaryEncoder::dualRotaryEncoder(uint8_t pin_A1,uint8_t pin_B1,uint8_t pin_A2,uint8_t pin_B2,uint8_t pin_SW, uint8_t delay, uint16_t ChangeCode1, uint16_t ChangeCode2, uint16_t switchCode)
:  _ChangeCode1(ChangeCode1)
,  _ChangeCode2(ChangeCode2)
,  _switchCode(switchCode)
,  _delay(delay)
{
  // use TWO03 mode when PIN_IN1, PIN_IN2 signals are both LOW or HIGH in latch position.
  rotaryType = DUAL;
  rotaryEncoder1 = new RotaryEncoder(pin_A1, pin_B1, RotaryEncoder::LatchMode::TWO03);
  rotaryEncoder2 = new RotaryEncoder(pin_A2, pin_B2, RotaryEncoder::LatchMode::TWO03);
  sw = new Button(pin_SW, _delay);
  sw->begin();
}

dualRotaryEncoder::dualRotaryEncoder(uint8_t pin_A1, uint8_t pin_B1, uint8_t pin_SW, uint8_t delay, uint16_t ChangeCode1, uint16_t switchCode)
:  _ChangeCode1(ChangeCode1)
,  _switchCode(switchCode)
,  _delay(delay)
{
  // use TWO03 mode when PIN_IN1, PIN_IN2 signals are both LOW or HIGH in latch position.
  rotaryType = SINGLE;

  rotaryEncoder1 = new RotaryEncoder(pin_A1, pin_B1, RotaryEncoder::LatchMode::TWO03);
  sw = new Button(pin_SW, _delay);
  sw->begin();
}

void dualRotaryEncoder::tick()
{

  rotaryEncoder1->tick(); // just call tick() to check the state.

  if ((m_dir = (int)rotaryEncoder1->getDirection()) != 0 ) {
    SendMessage(_ChangeCode1, (uint8_t) m_dir);
    message = (String)"RotaryEncoder 1,  m_dir = " + (int8_t) m_dir;
	  SendDebugMessage(message); 
  }

  if ( sw->pressed() ) {
    SendMessage(_switchCode, (uint8_t) 1);
    message = (String)"Knob Switch Pressed";
	  SendDebugMessage(message); 
  }
  if ( sw->released() ) {
    SendMessage(_switchCode, (uint8_t) 0);
    message = (String)"Knob Switch Released";
	  SendDebugMessage(message); 
  }

  if (rotaryType == DUAL) {
	  rotaryEncoder2->tick(); // just call tick() to check the state.

	  if ((m_dir = (int)rotaryEncoder2->getDirection()) != 0 ) {
      SendMessage(_ChangeCode2, (uint8_t) m_dir);
      message = (String)"RotaryEncoder 1, m_dir = " + (int8_t) m_dir;
		  SendDebugMessage(message); 
	  }
  }
  
}



