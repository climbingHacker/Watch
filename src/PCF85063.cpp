#include "PCF85063.h"

uint32_t PCF85063::getTime()
{
    Wire.beginTransmission(PCF85063_ADDR);
    Wire.write(RTC_SECOND_ADDR);
    Wire.endTransmission();
    Wire.requestFrom(PCF85063_ADDR, 7);
    int sec = Wire.read() & 0x7F;
    int min = Wire.read() & 0x7F;
    int hour = Wire.read() & 0x3F;
    int day = Wire.read() & 0x3F;
    int wday = Wire.read() & 0x07;
    int month = Wire.read() & 0x1F;
    int year = Wire.read() & 0xFF;
    uint32_t unix_time = sec;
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
    return unix_time;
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
