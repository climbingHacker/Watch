#include "PCF85063.h"

PCF85063::PCF85063() {}

time_t PCF85063::getTime()
{
    Wire.beginTransmission(PCF85063_ADDR);
    Wire.write(RTC_SECOND_ADDR);
    Wire.endTransmission();
    Wire.requestFrom(PCF85063_ADDR, 7);
    int sec = Wire.read() & 0x7F;
    sec = (sec & 0xF) + 10 * (sec >> 4);
    int min = Wire.read() & 0x7F;
    int hour = Wire.read() & 0x3F;
    int day = Wire.read() & 0x3F;
    Wire.read(); // don't process weekday
    int month = Wire.read() & 0x1F;
    int year = Wire.read() & 0xFF;
    time_t unix_time = sec;
    unix_time += min * 60;
    unix_time += hour * 60 * 60;
    unix_time += day * 24 * 60 * 60;
    switch (month)
    {
    case 1:
        break;
    case 2:
        unix_time += 31 * 24 * 60 * 60;
        break;
    case 3:
        if ((year + 10) % 4 == 0)
        {
            unix_time += 31 * 24 * 60 * 60\
            + 29 * 24 * 60 * 60;
        }
        else
        {
            unix_time += 31 * 24 * 60 * 60\
            + 28 * 24 * 60 * 60;
        }
        break;
    case 4:
        if ((year + 10) % 4 == 0)
        {
            unix_time += 31 * 24 * 60 * 60\
            + 29 * 24 * 60 * 60\
            + 31 * 24 * 60 * 60;
        }
        else
        {
            unix_time += 31 * 24 * 60 * 60\
            + 28 * 24 * 60 * 60\
            + 31 * 24 * 60 * 60;
        }
        break;
    case 5:
        if ((year + 10) % 4 == 0)
        {
            unix_time += 31 * 24 * 60 * 60\
            + 29 * 24 * 60 * 60\
            + 31 * 24 * 60 * 60\
            + 30 * 24 * 60 * 60;
        }
        else
        {
            unix_time += 31 * 24 * 60 * 60\
            + 28 * 24 * 60 * 60\
            + 31 * 24 * 60 * 60\
            + 30 * 24 * 60 * 60;
        }
        break;
        case 6:
            if ((year + 10) % 4 == 0)
            {
                unix_time += 31 * 24 * 60 * 60\
                + 29 * 24 * 60 * 60\
                + 31 * 24 * 60 * 60\
                + 30 * 24 * 60 * 60\
                + 31 * 24 * 60 * 60;
            }
            else
            {
                unix_time += 31 * 24 * 60 * 60\
                + 28 * 24 * 60 * 60\
                + 31 * 24 * 60 * 60\
                + 30 * 24 * 60 * 60\
                + 31 * 24 * 60 * 60;
            }
            break;
    case 7:
        if ((year + 10) % 4 == 0)
        {
            unix_time += 31 * 24 * 60 * 60\
            + 29 * 24 * 60 * 60\
            + 31 * 24 * 60 * 60\
            + 30 * 24 * 60 * 60\
            + 31 * 24 * 60 * 60\
            + 30 * 24 * 60 * 60;
        }
        else
        {
            unix_time += 31 * 24 * 60 * 60\
            + 28 * 24 * 60 * 60\
            + 31 * 24 * 60 * 60\
            + 30 * 24 * 60 * 60\
            + 31 * 24 * 60 * 60\
            + 30 * 24 * 60 * 60;
        }
        break;
    case 8:
        if ((year + 10) % 4 == 0)
        {
            unix_time += 31 * 24 * 60 * 60\
            + 29 * 24 * 60 * 60\
            + 31 * 24 * 60 * 60\
            + 30 * 24 * 60 * 60\
            + 31 * 24 * 60 * 60\
            + 30 * 24 * 60 * 60\
            + 31 * 24 * 60 * 60;
        }
        else
        {
            unix_time += 31 * 24 * 60 * 60\
            + 28 * 24*60*60\
            +31*24*60*60\
            +30*24*60*60\
            +31*24*60*60\
            +30*24*60*60;
        }
        break;
    case 9:
        if ((year + 10) % 4 == 0)
        {
            unix_time += 31 * 24 * 60 * 60\
            +29*24*60*60\
            +31*24*60*60\
            +30*24*60*60\
            +31*24*60*60\
            +30*24*60*60\
            +31*24*60*60;
        }
        else
        {
            unix_time += 31 * 24 * 60 * 60\
            +28*24*60*60\
            +31*24*60*60\
            +30*24*60*60\
            +31*24*60*60\
            +30*24*60*60\
            +31*24*60*60;
        }
        break;

    default:
        break;
    }
    unix_time += year * 365 * 24 * 60 * 60;
    return unix_time;
}

void PCF85063::getDateTime(int *year, int *month, int *mday, int *wday, int *hour, int *minute, int *second)
{
    Wire.beginTransmission(PCF85063_ADDR);
    Wire.write(RTC_SECOND_ADDR);
    Wire.endTransmission();
    Wire.requestFrom(PCF85063_ADDR, 7);
    *second = Wire.read() & 0x7F;
    *second = (*second & 0xF) + 10 * (*second >> 4); // covert from BDC
    *minute = Wire.read() & 0x7F;
    *minute = (*minute & 0xF) + 10 * (*minute >> 4); // covert from BDC
    *hour = Wire.read() & 0x3F;
    *hour = (*hour & 0xF) + 10 * (*hour >> 4); // covert from BDC
    *mday = Wire.read() & 0x3F;
    *mday = (*mday & 0xF) + 10 * (*mday >> 4); // covert from BDC
    *wday = Wire.read() & 0x07;
    *month = Wire.read() & 0x1F;
    *month = (*month & 0xF) + 10 * (*month >> 4); // covert from BDC
    *year = Wire.read() & 0xFF;
    *year = (*year & 0xF) + 10 * (*year >> 4) + 2000; // covert from BDC and add century
}

void PCF85063::getTime(int *hour, int *minute, int *second)
{
    Wire.beginTransmission(PCF85063_ADDR);
    Wire.write(RTC_SECOND_ADDR);
    Wire.endTransmission();
    Wire.requestFrom(PCF85063_ADDR, 7);
    *second = Wire.read() & 0x7F;
    *second = (*second & 0xF) + 10 * (*second >> 4);
    *minute = Wire.read() & 0x7F;
    *minute = (*minute & 0xF) + 10 * (*minute >> 4);
    *hour = Wire.read() & 0x3F;
    *hour = (*hour & 0xF) + 10 * (*hour >> 4);
    // don't process date info further
    Wire.read() & 0x3F;
    Wire.read() & 0x07;
    Wire.read() & 0x1F;
    Wire.read() & 0xFF;
}

int PCF85063::getYear()
{
    Wire.beginTransmission(PCF85063_ADDR);
    Wire.write(RTC_YEAR_ADDR);
    Wire.endTransmission();
    Wire.requestFrom(PCF85063_ADDR, 1);
    int year = Wire.read() + 1970; // RTC year calculation begins at UNIX epoch
    return year;
}
int PCF85063::getMonth()
{
    Wire.beginTransmission(PCF85063_ADDR);
    Wire.write(RTC_MONTH_ADDR);
    Wire.endTransmission();
    Wire.requestFrom(PCF85063_ADDR, 1);
    uint8_t m = Wire.read();
    return m;
}
void PCF85063::setTime(time_t timestamp)
{
    uint8_t buffer;
    struct tm *timegmt = gmtime(&timestamp);
    Wire.beginTransmission(PCF85063_ADDR);
    Wire.write(RTC_SECOND_ADDR);
    buffer = (timegmt->tm_sec / 10) << 4; // convert to BCD
    buffer += timegmt->tm_sec % 10;
    Wire.write(buffer & 0x7F); // write seconds
    buffer = (timegmt->tm_min / 10) << 4; // convert to BCD
    buffer += timegmt->tm_min % 10;
    Wire.write(buffer & 0x7F);
    buffer = (timegmt->tm_hour / 10) << 4; // convert to BCD
    buffer += timegmt->tm_hour % 10;
    Wire.write(buffer & 0x3F);
    buffer = (timegmt->tm_mday / 10) << 4; // convert to BCD
    buffer += timegmt->tm_mday % 10;
    Wire.write(buffer & 0x3F);
    buffer = timegmt->tm_wday; 
    Wire.write(buffer & 0x07);
    buffer = (timegmt->tm_mon / 10) << 4; // convert to BCD
    buffer += timegmt->tm_mon % 10;
    Wire.write(buffer & 0x1F);
    int year = timegmt->tm_year % 100; // century years
    buffer = (year / 10) << 4; // convert to BCD
    buffer += year % 10;
    Wire.write(buffer & 0xFF);
    Wire.endTransmission();
}