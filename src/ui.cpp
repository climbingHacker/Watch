#include "ui.h"

lv_obj_t *label;
lv_obj_t *tmLabel;


void setup_ui() {
    lv_obj_t * layout = lv_obj_create(lv_screen_active());
	lv_obj_set_flex_flow(layout, LV_FLEX_FLOW_COLUMN);
	lv_obj_set_size(layout, LCD_HEIGHT, LCD_WIDTH );

	lv_obj_t *button = lv_button_create(layout);
	lv_obj_t *labelBtn = lv_label_create(button);
	lv_obj_t *ipLabel = lv_label_create(layout);
	tmLabel = lv_label_create(layout);

	lv_label_set_text(labelBtn, "test");
	lv_obj_center(button);
	lv_obj_add_event_cb(button, sleep_cb, LV_EVENT_PRESSED, NULL);
    label = lv_label_create(layout);
    lv_obj_set_style_text_font(label, &lv_font_montserrat_48, 0);
	lv_label_set_text_fmt(ipLabel, "IP: %s", WiFi.localIP().toString().c_str());
    lv_timer_create(update_timer, 1000, NULL);
	Serial.println(time(NULL));

}