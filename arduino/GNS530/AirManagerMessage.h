#ifndef airManagerMessage_h
#define airManagerMessage_h

#include "Arduino.h"
#include <si_message_port.hpp>


static void message_callback(uint16_t message_id, struct SiMessagePortPayload* payload);
//void new_message_callback(uint16_t message_id, struct SiMessagePortPayload* payload)
void initMessagePort();
void messageTick();
void SendMessage(uint16_t freqChangeCode, uint8_t m_dir);
void SendDebugMessage(String message);

#endif