#ifndef ONBOARD_H
#define ONBOARD_H

#include <Arduino.h>
#include <lvgl.h>
#include <SPI.h>
#include <Wire.h>
#include <src/drivers/display/st7789/lv_st7789.h>

#define LCD_WIDTH 240
#define LCD_HEIGHT 280

// ST7789V2 LCD
#define LCD_DC          4
#define LCD_CS          5
#define LCD_SCK         6
#define LCD_MOSI        7
#define LCD_RST         8
#define LCD_BL          15
#define LCD_GAP_X       0
#define LCD_GAP_Y       20      // 240x280 glass inside a 240x320 RAM
#define LCD_SPI_HZ      40000000
#define LCD_BUF_LINES   20


// I2C
#define SHARED_SCL 10
#define SHARED_SDA 11
#define I2C_HZ 400000

// CST816S Touch
#define TOUCH_RST 13
#define TOUCH_INT 14
#define TOUCH_I2C_ADDR 0x15

// QMI8658C Gyro
#define GYRO_INT 38
#define GYRO_I2C_ADDR 0x6B

// PCF85063ATL RTC
#define RTC_INT 39
#define RTC_I2C_ADDR 0x51

extern lv_display_t *display;
bool onboard_setup(void);
static void setDisplayRotation(lv_display_rotation_t rotation);


#endif // ONBOARD_H