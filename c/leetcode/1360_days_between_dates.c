#include <stdio.h>
#include <stdlib.h>

#include "leetcode.h"

static bool isLeapYear(int year) { return year % 4 == 0 && (year % 100 != 0 || year % 400 == 0); }

// Days since 1971-01-01, the earliest date in the problem. Input is YYYY-MM-DD.
static int toDays(const char *date) {
    static const int daysInMonth[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    int year, month, day;
    sscanf(date, "%d-%d-%d", &year, &month, &day);
    int days = day - 1;
    for (int y = 1971; y < year; y++) days += 365 + isLeapYear(y);
    for (int m = 1; m < month; m++) days += daysInMonth[m - 1];
    return days + (month > 2 && isLeapYear(year));
}

int daysBetweenDates(const char *a, const char *b) { return abs(toDays(a) - toDays(b)); }
