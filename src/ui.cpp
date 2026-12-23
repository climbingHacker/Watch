#include "ui.h"

lv_obj_t *clocklbl;
lv_obj_t *datelbl;



void setup_ui() {
    lv_obj_t * tabview = lv_tabview_create(lv_screen_active());
    //setup tabs
    lv_obj_t * clockTab =lv_tabview_add_tab(tabview, "Clock");
    lv_obj_t * miscTab =lv_tabview_add_tab(tabview, "Misc");
    lv_obj_t * clockTabLayout = lv_obj_create(clockTab);
    lv_obj_t * miscTabLayout = lv_obj_create(miscTab);
    lv_tabview_set_tab_bar_size(tabview, LV_PCT(13)); // make tab bar smaller
    // setup flex direction
	lv_obj_set_flex_flow(clockTabLayout, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_flex_flow(miscTabLayout, LV_FLEX_FLOW_COLUMN);

    lv_obj_set_flex_align(clockTabLayout, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
    // make layouts as big as there's space
	lv_obj_set_size(miscTabLayout, LV_PCT(100), LV_PCT(100));
    lv_obj_set_size(clockTabLayout, LV_PCT(100), LV_PCT(100));

	lv_obj_t *button = lv_button_create(miscTabLayout);
	lv_obj_t *labelBtn = lv_label_create(button);
	lv_obj_t *ipLabel = lv_label_create(miscTabLayout);

	lv_label_set_text(labelBtn, "test");
	lv_obj_add_event_cb(button, sleep_cb, LV_EVENT_PRESSED, NULL);
    clocklbl = lv_label_create(clockTabLayout);
    datelbl = lv_label_create(clockTabLayout);
    lv_obj_set_style_text_font(clocklbl, &lv_font_montserrat_48, 0);
	lv_label_set_text_fmt(ipLabel, "IP: %s", WiFi.localIP().toString().c_str());
    lv_timer_create(update_timer, 1000, NULL);
	Serial.println(time(NULL));

}