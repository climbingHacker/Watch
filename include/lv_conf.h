/**
 * @file lv_conf.h
 * LVGL v9 configuration for the Waveshare ESP32-S3-Touch-LCD-1.69.
 *
 * LVGL 9 provides a built-in default for every option in lv_conf_internal.h,
 * so only settings that must differ from those defaults are listed here.
 */

#ifndef LV_CONF_H
#define LV_CONF_H

#include <stdint.h>

/*====================
   COLOR SETTINGS
 *====================*/

/* No entry needed: LV_COLOR_DEPTH is deprecated in 9.6 (it emits a warning)
 * and the built-in default is already RGB565, which is what this panel wants.
 * If you prefer to be explicit, use the replacement symbol instead:
 *     #define LV_COLOR_FORMAT_DEFAULT LV_COLOR_FORMAT_RGB565
 */

/*====================
   DISPLAY DRIVERS
 *====================*/

/* Both are required. lv_st7789.c is a thin wrapper around the generic MIPI
 * driver, and lv_lcd_generic_mipi.h is guarded by LV_USE_GENERIC_MIPI.
 * Enabling only LV_USE_ST7789 compiles to nothing. */
#define LV_USE_GENERIC_MIPI 1
#define LV_USE_ST7789       1

/*====================
   LOGGING
 *====================*/

/* LV_LOG_PRINTF is only legal when LV_USE_LOG is enabled - LVGL enforces that
 * with an #error, so these three must move together. Comment out all three to
 * drop the logging code and save flash once the board is working. */
#define LV_USE_LOG    1
#define LV_LOG_LEVEL  LV_LOG_LEVEL_WARN
#define LV_LOG_PRINTF 1

/*====================
   FONTS
 *====================*/

#define LV_FONT_MONTSERRAT_14 1
#define LV_FONT_MONTSERRAT_48 1

/*====================
   EXTRAS
 *====================*/

#define LV_USE_PERF_MONITOR   0
#define LV_BUILD_EXAMPLES     0
#define LV_USE_DEMO_WIDGETS   0
#define LV_USE_DEMO_BENCHMARK 0

#endif /* LV_CONF_H */