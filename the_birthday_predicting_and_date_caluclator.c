#include <stdio.h>

const char *calculate_birthday(float date, int age) {
    static char result[256];
    int birth_year = (int)date - age;
    float current_age = date - birth_year;
    float next_year = date + 1.0f;
    float next_year_age = current_age + 1.0f;

    if (age < 0) {
        snprintf(result, sizeof(result),
                 "Don't play with me, what's your true age?");
    } else if (age == 0) {
        snprintf(result, sizeof(result),
                 "Welcome to the world, new player!<br>"
                 "Current age: %.1f<br>In %.0f, I'll be %.1f years old.",
                 current_age, next_year, next_year_age);
    } else {
        snprintf(result, sizeof(result),
                 "Your birth year is %d.<br>Current age: %.1f<br>"
                 "In %.0f, you'll be %.1f years old.",
                 birth_year, current_age, next_year, next_year_age);
    }

    return result;
}
