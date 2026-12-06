#include "myButton.h"
#include "AirManagerMessage.h"

//myButton::myButton(struct buttonInfo *buttonList, uint8_t noOfButton)
myButton::myButton(uint8_t delay)
:  _delay(delay)
//, _noOfButton(noOfButton)
{
  int i;
  // use TWO03 mode when PIN_IN1, PIN_IN2 signals are both LOW or HIGH in latch position.
  for(i=0; i < c_noOfButton; i++) {
    sw[i] = new Button(buttonList[i].pin, delay);
    sw[i]->begin();
  }
}

void myButton::tick()
{

  for (int i=0; i < c_noOfButton; i++) {
    if ( sw[i]->pressed() ) {
//      Serial.print("presed ->");
      SendMessage(buttonList[i].code, (uint8_t) 1);
//      Serial.println("<- presed");
    }
    if ( sw[i]->released() ) { 
      SendMessage(buttonList[i].code, (uint8_t) 0); 
//      Serial.println("<- released");
    }
  }

}

void myButton::printList(uint8_t buttonNo)
{

    if ( sw[buttonNo]->pressed() ) {
//      SendMessage(buttonList[buttonNo].code, (uint8_t) 1);
//      Serial.print("pressed -> ");
//      while (!sw[buttonNo]->released()) ;
    }
    if ( sw[buttonNo]->released() ) {
//      SendMessage(buttonList[buttonNo].code, (uint8_t) 0);
//      Serial.println("released");
    }

}

