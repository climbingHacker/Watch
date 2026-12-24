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

void update_clock(lv_timer_t *timer)
{
	int sec;
	int mins;
	int hou;
	int mday;
	int wday;
	char wdaystr[4];
	int month;
	int year;
	extRtc.getDateTime(&year, &month, &mday, &wday, &hou, &mins, &sec);
	switch (wday) {
		case 0:
			strcpy(wdaystr, "Mon");
			break;
		case 1:
			strcpy(wdaystr, "Tue");
			break;
		case 2:
			strcpy(wdaystr, "Wed");
			break;
		case 3:
			strcpy(wdaystr, "Thu");
			break;
		case 4:
			strcpy(wdaystr, "Fri");
			break;
		case 5:
			strcpy(wdaystr, "Sat");
			break;
		case 6:
			strcpy(wdaystr, "Sun");
			break;
	}
    char timestr[9];
	char datestr[20];
    sprintf(timestr, "%02u:%02u:%02u", hou, mins, sec);
	sprintf(datestr, "%s %02u.%02u.%02u", wdaystr, mday, month, year);
    lv_label_set_text(clocklbl, timestr);
	lv_label_set_text(datelbl, datestr);
	lv_label_set_text_fmt(ipLabel, "IP: %s", WiFi.localIP().toString().c_str());
}