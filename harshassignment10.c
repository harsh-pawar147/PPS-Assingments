#include <stdio.h>
#include <time.h>

int isLeapYear(int year) {
    return (year % 400 == 0) || (year % 4 == 0 && year % 100 != 0);
}

// Returns day of week for Jan 1 of 'year' using <time.h> (0 = Sunday, 1 = Monday, ..., 6 = Saturday)
int getFirstDayOfYear(int year) {
    struct tm date = {0};
    date.tm_year = year - 1900; // Years since 1900
    date.tm_mon = 0;           // January
    date.tm_mday = 1;          // 1st of the month
    date.tm_isdst = -1;

    if (mktime(&date) == -1) {
        return 0;
    }
    return date.tm_wday;
}

int main() {
    int year, month, day, startDay, daysInMonth;

    const char *months[] = {
        "January", "February", "March", "April",
        "May", "June", "July", "August",
        "September", "October", "November", "December"
    };

    int monthDays[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

    printf("Enter the year: ");
    if (scanf("%d", &year) != 1) {
        printf("Invalid input.\n");
        return 1;
    }

    if (isLeapYear(year)) {
        monthDays[1] = 29;
    }

    startDay = getFirstDayOfYear(year);

    printf("\n==================== CALENDAR - %d ====================\n", year);

    for (month = 0; month < 12; month++) {
        daysInMonth = monthDays[month];

        printf("\n  ------------ %s %d ------------\n", months[month], year);
        printf("  Sun  Mon  Tue  Wed  Thu  Fri  Sat\n");

        // Print leading spaces before the 1st day of the month
        for (day = 0; day < startDay; day++) {
            printf("     ");
        }

        // Print all days of the month
        for (day = 1; day <= daysInMonth; day++) {
            printf("%5d", day);
            startDay++;
            if (startDay > 6) {
                startDay = 0;
                printf("\n");
            }
        }

        // Move to next line if the month didn't end on Saturday
        if (startDay != 0) {
            printf("\n");
        }
    }

    return 0;
}