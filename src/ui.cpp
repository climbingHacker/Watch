#include "ui.h"

lv_obj_t *clocklbl;
lv_obj_t *datelbl;
lv_obj_t *ipLabel;

// helper functions for lvgl
void wifi_cb(lv_event_t *e) {
    connect_WIFI();
}
void time_cb(lv_event_t *e) {
    getTime();
}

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

	lv_obj_t *deepsleepBtn = lv_button_create(miscTabLayout);
    lv_obj_t *wifiBtn = lv_button_create(miscTabLayout);
    lv_obj_t *timeBtn = lv_button_create(miscTabLayout);

	lv_obj_t *deepsleepBtnLbl = lv_label_create(deepsleepBtn);
    lv_obj_t *wifiBtnLbl = lv_label_create(wifiBtn);
    lv_obj_t *timeBtnLbl = lv_label_create(timeBtn);
	ipLabel = lv_label_create(miscTabLayout);

	lv_label_set_text(deepsleepBtnLbl, "deepsleep");
	lv_label_set_text(wifiBtnLbl, "connect WIFI");
	lv_label_set_text(timeBtnLbl, "sync Time");

	lv_obj_add_event_cb(deepsleepBtn, sleep_cb, LV_EVENT_PRESSED, NULL);
    lv_obj_add_event_cb(wifiBtn, wifi_cb, LV_EVENT_PRESSED, NULL);
    lv_obj_add_event_cb(timeBtn, time_cb, LV_EVENT_PRESSED, NULL);
    clocklbl = lv_label_create(clockTabLayout);
    datelbl = lv_label_create(clockTabLayout);
    lv_obj_set_style_text_font(clocklbl, &lv_font_montserrat_48, 0);
	lv_label_set_text_fmt(ipLabel, "IP: %s", WiFi.localIP().toString().c_str());
    lv_timer_create(update_clock, 1000, NULL);

}