#include "airManagerMessage.h"

SiMessagePort* messagePort;

static void message_callback(uint16_t message_id, struct SiMessagePortPayload* payload) {
//void new_message_callback(uint16_t message_id, struct SiMessagePortPayload* payload) {
	// Do something with a message from Air Manager or Air Player

	// The arguments are only valid within this function!
	// Make a clone if you want to store it

	if (payload == NULL) {
		messagePort->DebugMessage(SI_MESSAGE_PORT_LOG_LEVEL_INFO, (String)"Received without payload");
	}
	else {
		switch(payload->type) {
			case SI_MESSAGE_PORT_DATA_TYPE_BYTE:
				messagePort->DebugMessage(SI_MESSAGE_PORT_LOG_LEVEL_INFO, (String)"Received from GNS530 " + payload->len + " bytes: " + payload->data_byte[0]);
				break;
			case SI_MESSAGE_PORT_DATA_TYPE_STRING:
				messagePort->DebugMessage(SI_MESSAGE_PORT_LOG_LEVEL_INFO, (String)"Received from GNS530 string: " + payload->data_string);
				break;
			case SI_MESSAGE_PORT_DATA_TYPE_INTEGER:
				messagePort->DebugMessage(SI_MESSAGE_PORT_LOG_LEVEL_INFO, (String)"Received from GNS530 " + payload->len + " integers" + payload->data_int[0]);
				break;
			case SI_MESSAGE_PORT_DATA_TYPE_FLOAT:
				messagePort->DebugMessage(SI_MESSAGE_PORT_LOG_LEVEL_INFO, (String)"Received from GNS530 " + payload->len + " floats" + payload->data_float[0]);
				break;
		}
	}
}

void initMessagePort() {
//void initMessagePort() {

	messagePort = new SiMessagePort(SI_MESSAGE_PORT_DEVICE_ARDUINO_MEGA_2560, SI_MESSAGE_PORT_CHANNEL_A, message_callback);

}

void messageTick() {
  messagePort->Tick();
}

void SendMessage(uint16_t freqChangeCode, uint8_t m_dir) {

  messagePort->SendMessage(freqChangeCode, (uint8_t) m_dir);
}

void SendDebugMessage(String message) {

  messagePort->DebugMessage(SI_MESSAGE_PORT_LOG_LEVEL_INFO, (String) message);
}
