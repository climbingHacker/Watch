#include <Arduino.h>
#include "utils.h"
#include "ui.h"




void setup()
{
	// Initialize hardware and configuration here.
	Serial.begin(115200);
	delay(500);
	if (!onboard_setup())
	{
		Serial.println("onboard_setup() failed");
		while (true)
			delay(100);
	}
	connect_WIFI();
	getTime();
	setDisplayRotation(LV_DISPLAY_ROTATION_90);
	setup_ui();

}

void loop()
{
	// Main application logic goes here.
	lv_timer_handler();
	delay(5);
}
