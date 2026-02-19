#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Tomohiko Sakamoto algorithm: 0=Sun 1=Mon 2=Tue 3=Wed 4=Thu 5=Fri 6=Sat */
int day_of_week(int day, int month, int year)
{
    static const int t[] = {0, 3, 2, 5, 0, 3, 5, 1, 4, 6, 2, 4};
    if (month < 3)
        year--;
    return (year + year/4 - year/100 + year/400 + t[month-1] + day) % 7;
}

int is_leap_year(int year)
{
    return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
}

int days_in_month(int month, int year)
{
    static const int days[] = {31,28,31,30,31,30,31,31,30,31,30,31};
    if (month == 2 && is_leap_year(year))
        return 29;
    return days[month - 1];
}

int validate_date(int day, int month, int year)
{
    if (year < 1 || year > 9999) {
        fprintf(stderr, "Error: year %d is out of range (1-9999).\n", year);
        return 0;
    }
    if (month < 1 || month > 12) {
        fprintf(stderr, "Error: month %d is out of range (1-12).\n", month);
        return 0;
    }
    int max_day = days_in_month(month, year);
    if (day < 1 || day > max_day) {
        fprintf(stderr, "Error: day %d is out of range (1-%d) for %02d/%d.\n",
                day, max_day, month, year);
        return 0;
    }
    return 1;
}

int main(int argc, char *argv[])
{
    static const char *weekday_names[] = {
        "Sunday", "Monday", "Tuesday", "Wednesday",
        "Thursday", "Friday", "Saturday"
    };
    static const char *month_names[] = {
        "", "January", "February", "March", "April", "May", "June",
        "July", "August", "September", "October", "November", "December"
    };

    if (argc != 2) {
        fprintf(stderr, "Usage: %s <ddmmyyyy>\n", argv[0]);
        fprintf(stderr, "Example: %s 25122024\n", argv[0]);
        return EXIT_FAILURE;
    }

    const char *input = argv[1];
    size_t len = strlen(input);

    if (len != 8) {
        fprintf(stderr, "Error: expected exactly 8 digits (ddmmyyyy), got %zu.\n", len);
        return EXIT_FAILURE;
    }

    for (size_t i = 0; i < len; i++) {
        if (input[i] < 48 || input[i] > 57) {
            fprintf(stderr, "Error: non-digit character at position %zu.\n", i + 1);
            return EXIT_FAILURE;
        }
    }

    char buf[5];
    buf[0] = input[0]; buf[1] = input[1]; buf[2] = 0;
    int day = atoi(buf);
    buf[0] = input[2]; buf[1] = input[3]; buf[2] = 0;
    int month = atoi(buf);
    buf[0] = input[4]; buf[1] = input[5];
    buf[2] = input[6]; buf[3] = input[7]; buf[4] = 0;
    int year = atoi(buf);

    if (!validate_date(day, month, year))
        return EXIT_FAILURE;

    int dow = day_of_week(day, month, year);
    printf("%s, %d %s %d\n", weekday_names[dow], day, month_names[month], year);
    return EXIT_SUCCESS;
}
