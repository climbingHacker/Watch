#ifndef UTILS_H
#define UTILS_H

#include "driver/rtc_io.h"
#include "onboard.h"
// wake on touch
#define WAKEUP_GPIO GPIO_NUM_14
#define TP_RST_PIN  GPIO_NUM_13

void sleep_cb(lv_event_t *e);

#endif // UTILS_H