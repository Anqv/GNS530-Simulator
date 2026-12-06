#ifndef dualrotaryencoder_h
#define dualrotaryencoder_h

#include "Arduino.h"
#include <Button.h>
#include <RotaryEncoder.h>

class dualRotaryEncoder
{
	public:
		dualRotaryEncoder(uint8_t pin_A1, uint8_t pin_A2, uint8_t pin_B1, uint8_t pin_B2, uint8_t pin_SW, uint8_t delay, uint16_t ChangeCode1, uint16_t ChangeCode2, uint16_t SwitchCode);
		dualRotaryEncoder(uint8_t pin_A1, uint8_t pin_B1, uint8_t pin_SW, uint8_t delay, uint16_t ChangeCode1, uint16_t switchCode);
		void tick();

		RotaryEncoder *rotaryEncoder1 = nullptr;
		RotaryEncoder *rotaryEncoder2 = nullptr;
		Button *sw = nullptr;
		
		const static bool PRESSED = LOW;
		const static bool RELEASED = HIGH;
		
		enum rotary_t {
			SINGLE,
			DUAL
		}; 
		
	private:
		uint8_t   	_pin_A1;
		uint8_t   	_pin_A2;
		uint8_t   	_pin_B1;
		uint8_t   	_pin_B2;
		uint8_t   	_pin_SW;
		uint8_t  	  _delay;
		uint16_t   	_ChangeCode1;
		uint16_t   	_ChangeCode2;
		uint16_t   	_switchCode;
		uint8_t   	m_dir;
		String    	message;
		rotary_t 	rotaryType;
};

#endif