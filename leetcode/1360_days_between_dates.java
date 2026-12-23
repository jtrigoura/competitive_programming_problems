class DaysBetweenDates {
    private static final int[] DAYS_IN_MONTH = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

    static int daysBetweenDates(String a, String b) {
        return Math.abs(toDays(a) - toDays(b));
    }

    // Days since 1971-01-01, the earliest date in the problem. Input is YYYY-MM-DD.
    private static int toDays(String date) {
        int year = Integer.parseInt(date.substring(0, 4));
        int month = Integer.parseInt(date.substring(5, 7));
        int days = Integer.parseInt(date.substring(8, 10)) - 1;
        for (int y = 1971; y < year; y++) days += isLeapYear(y) ? 366 : 365;
        for (int m = 1; m < month; m++) days += DAYS_IN_MONTH[m - 1];
        return month > 2 && isLeapYear(year) ? days + 1 : days;
    }

    private static boolean isLeapYear(int year) {
        return year % 4 == 0 && (year % 100 != 0 || year % 400 == 0);
    }
}
