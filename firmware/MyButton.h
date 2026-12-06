#ifndef MyButton_h
#define MyButton_h

#include "Arduino.h"
#include <Button.h>
#include "MyButton.h"
#include "buttonDefinitions.h"
#include "AMCodeDefinitions.h"
#include <Vector.h>
#include <String.h>

class myButton
{
	public:

	struct buttonInfo {
		uint16_t code;
		uint8_t pin;
		String text;
	};
	
  buttonInfo buttonList[15] = {
//myButton::buttonInfo buttonList[15] = {
	{COM_FLIP_CODE , COM_FLIP_PIN    , "COM FLIP Button"},
	{VNAV_FLIP_CODE, VNAV_FLIP_PIN   , "VNAV FLIP Button"},
	{CDI_CODE      , CDI_PIN         , "CDI Button"},
	{OBS_CODE      , OBS_PIN         , "OBS Button"},
	{MSG_CODE      , MSG_PIN         , "MSG Button"},
	{FPL_CODE      , FPL_PIN         , "FPL Button"},
	{VNAV_CODE     , VNAV_PIN        , "VNAV Button"},
	{PROC_CODE     , PROC_PIN        , "PROC Button"},
	{RNG_UP_CODE   , RNG_UP_PIN      , "RNG_UP Button"},
	{RNG_DOWN_CODE , RNG_DOWN_PIN    , "RNG_DOWN Button"},
	{DIRECT_TO_CODE, DIRECT_TO_PIN   , "DIRECT_TO Button"},
	{MENU_CODE     , MENU_PIN        , "MENU Button"},
	{CLR_CODE      , CLR_PIN         , "CLR Button"},
	{ENT_CODE      , ENT_PIN         , "ENT Buttom"}
};


  //myButton::buttonInfo buttonList[]
	//Vector<buttonInfo_t> buttonList_t;

//		myButton(struct buttonInfo *buttonList, uint8_t noOfButton);
		myButton(uint8_t delay);
		void tick();
		void printList(uint8_t buttonNo);
		const static bool PRESSED = LOW;

		const static int c_noOfButton = 14;
	
		Button *sw[10] = { nullptr };

	private:
    struct buttonInfo* _buttonList;
    uint8_t   _delay;
    String    message;

};

#endif