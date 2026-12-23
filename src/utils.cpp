#include "utils.h"
#include "ui.h"

PCF85063 extRtc;

// wake on touch
void sleep_cb(lv_event_t *e)
{	
	rtc_gpio_init(WAKEUP_GPIO);
	rtc_gpio_set_direction(WAKEUP_GPIO, RTC_GPIO_MODE_INPUT_ONLY);
	rtc_gpio_pullup_en(WAKEUP_GPIO);
	rtc_gpio_pulldown_dis(WAKEUP_GPIO);
	esp_sleep_enable_ext0_wakeup(WAKEUP_GPIO, 0);

	rtc_gpio_init(TP_RST_PIN);
	rtc_gpio_set_direction(TP_RST_PIN, RTC_GPIO_MODE_OUTPUT_ONLY);
	rtc_gpio_set_level(TP_RST_PIN, 1);
	rtc_gpio_hold_en(TP_RST_PIN);
	delay(1000);
	esp_deep_sleep_start();
}

void connect_WIFI() {
	Serial.println("\nConnecting...");
	WiFi.mode(WIFI_STA);
	WiFi.disconnect(true);
	WiFi.begin(SSID, PASSWORD);
    while(WiFi.status() != WL_CONNECTED){
        Serial.print(".");
        delay(100);
    }

    Serial.println("\nConnected to the WiFi network");
    Serial.print("IP: ");
    Serial.println(WiFi.localIP());
}
unsigned long getTime(void) {
	configTime(GMTOFFSET, DAYLIGHTOFFSET, NTPSRV);
	time_t now = time(NULL);
	extRtc.setTime(now);
	return now;
}

void update_timer(lv_timer_t *timer)
{
	int sec;
	int mins;
	int hou;
    // std::string time;
    // std::ostringstream tim;
	extRtc.getTime(&hou, &mins, &sec);
    char timestr[20];
    sprintf(timestr, "%02u:%02u:%02u", hou, mins, sec);
    // tim << hou << ":" << mins << ":" << sec;
    // tim >> time;
    lv_label_set_text(label, timestr);
    // Serial.println("set time");
	lv_label_set_text_fmt(tmLabel, "%lld", time(NULL));
}