#include <Arduino.h>
// Arduino framework structure
#include "onboard.h"

void setup()
{
	// Initialize hardware and configuration here.
	if (!onboard_setup())
	{
		Serial.println("onboard_setup() failed");
		while (true)
			delay(100);
	}
	lv_obj_t *button = lv_button_create(lv_screen_active());
	lv_obj_t *label = lv_label_create(button);

	lv_label_set_text(label, "test");
	lv_obj_center(button);
}

void loop()
{
	// Main application logic goes here.
	lv_timer_handler();
	delay(5);
}
