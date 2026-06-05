#include <Arduino.h>
#include <SPI.h>
#include "mcp_can.h"
#include "can-serial.h"
#include "mcp2515_can.h"

#define MOSI 19
#define MISO 16
#define SCK 18
#define CS 17
// #define INT 20

mcp2515_can CAN(CS);
uint32_t serialLedTime = 0;

void processSerialData();

void setup()
{
	pinMode(LED_BUILTIN, OUTPUT);
	digitalWrite(LED_BUILTIN, LOW);

	Serial.begin(115200);

	SPI.setMISO(MISO);
	SPI.setMOSI(MOSI);
	SPI.setSCK(SCK);
	SPI.setCS(CS);

	Can232::attach(&CAN);
	Can232::init(CAN_500KBPS, MCP_8MHz);
}

void loop()
{
	Can232::loop();
	processSerialData();
}

void loop1()
{
	if (serialLedTime && millis() > serialLedTime)
	{
		digitalWrite(LED_BUILTIN, LOW);
		serialLedTime = 0;
	}
}

void processSerialData()
{
	if (Serial.available())
	{
		Can232::serialEvent();
		digitalWrite(LED_BUILTIN, HIGH);
		serialLedTime = millis() + 5;
	}
}
