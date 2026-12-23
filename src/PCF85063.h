#include "Wire.h"
#include "time.h"

#ifndef PCF85063_H
#define PCF85063_H

#define PCF85063_ADDR 0x51 // I2C address of the PCF85063 RTC

// registar overview - crtl & status reg
#define RTC_CTRL_1 			0x0
#define RTC_CTRL_2 			0x01
#define RTC_OFFSET 			0x02
#define RTC_RAM_by 			0x03
// registar overview - time & data reg
#define RTC_SECOND_ADDR		0x04
#define RTC_MINUTE_ADDR		0x05
#define RTC_HOUR_ADDR		0x06
#define RTC_DAY_ADDR		0x07
#define RTC_WDAY_ADDR		0x08
#define RTC_MONTH_ADDR		0x09
#define RTC_YEAR_ADDR		0x0A	// years 0-99; calculate real year = 1970 + RCC reg year

class PCF85063
{
private:
    /* data */
public:

    PCF85063();
    /**
     * @brief Returns UNIX-Time
     * 
     * @return int 
     */
    time_t getTime();
    /**
     * @brief Writes Date and Time to the passed pointers
     * 
     * @param year 
     * @param month 
     * @param day 
     * @param hour 
     * @param minute 
     * @param second 
     */
    void getDateTime(int *year, int *month, int *mday, int *wday, int *hour, int *minute, int *second);
    /**
     * @brief Writes Time to the passed pointers
     * 
     * @param hour 
     * @param minute 
     * @param second 
     */
    void getTime(int *hour, int *minute, int *second);
    /**
     * @brief Writes Date to the passed pointers
     * 
     * @param year 
     * @param month 
     * @param day 
     */
    void getDate(int *year, int *month, int *day);
    /**
     * @brief Get the currentt Day of the Month
     * 
     * @return int 
     */
    int getDay();
    /**
     * @brief Get the currentt Month of the Year
     * 
     * @return int 
     */
    int getMonth();
    /**
     * @brief Get the currentt Year
     * 
     * @return int 
     */
    int getYear();
    /**
     * @brief Get the currentt Hour
     * 
     * @return int 
     */
    int getHour();
    /**
     * @brief Get the currentt Minute
     * 
     * @return int 
     */
    int getMinute();
    /**
     * @brief Get the currentt Second
     * 
     * @return int 
     */
    int getSecond();
    /**
     * @brief Set the current UNIX Time
     * 
     * @param int time Set time using
     */
    void setTime(time_t timestamp);
    void setTime(int* year, int month, int day, int hour, int minute, int second, int millis);
    void setYear(int year);
    void setMonth(int month);
    void setDay(int day);
    void setHour(int hour);
    void setMinute(int minute);
    void setSecond(int second);


};
#endif // PCF85063_H