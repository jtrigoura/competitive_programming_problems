#pragma once
#include <cstdlib>
#include <string_view>

inline bool isLeapYear(int year)
{
    return year % 4 == 0 && (year % 100 != 0 || year % 400 == 0);
}

inline int parseDigits(std::string_view digits)
{
    int value = 0;
    for (const char c : digits)
        value = value * 10 + (c - '0');
    return value;
}

// Days since 1971-01-01, the earliest date in the problem. Input is YYYY-MM-DD.
inline int toDays(std::string_view date)
{
    static constexpr int daysInMonth[] = { 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
    const int year = parseDigits(date.substr(0, 4));
    const int month = parseDigits(date.substr(5, 2));
    int days = parseDigits(date.substr(8, 2)) - 1;

    for (int y = 1971; y < year; ++y)
        days += 365 + isLeapYear(y);
    for (int m = 1; m < month; ++m)
        days += daysInMonth[m - 1];
    return days + (month > 2 && isLeapYear(year));
}

inline int daysBetweenDates(std::string_view a, std::string_view b)
{
    return std::abs(toDays(a) - toDays(b));
}
