#ifndef ONBOARD_H
#define ONBOARD_H

#define LCD_WIDTH 240
#define LCD_HEIGHT 280
#define LCD_ROTATION 0

// ST7789V2 LCD
#define LCD_DC 4
#define LCD_CS 5
#define LCD_CLK 6
#define LCD_DIN 7
#define LCD_RST 8

// I2C
#define SHARED_SCL 10
#define SHARED_SDA 11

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

#endif // ONBOARD_H