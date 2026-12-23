#ifndef UTILS_H
#define UTILS_H
#include <WiFi.h>
#include "driver/rtc_io.h"
#include "onboard.h"
#include "time.h"
#include "wireless-config.h"
#include "PCF85063.h"
// wake on touch
#define WAKEUP_GPIO GPIO_NUM_14
#define TP_RST_PIN  GPIO_NUM_13

#define NTPSRV "pool.ntp.org"
#define GMTOFFSET  3600
#define DAYLIGHTOFFSET 3600
extern PCF85063 extRtc;

void sleep_cb(lv_event_t *e);
void connect_WIFI();
unsigned long getTime(void);
void update_timer(lv_timer_t *timer);

#endif // UTILS_H