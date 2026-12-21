#include <stdio.h>

const char *calculate_birthday(float date, float age) {
    static char result[384];
    float birth_year = date - age;
    float next_year = date + 1.0f;
    float next_year_age = age + 1.0f;

    if (age < 0) {
        snprintf(result, sizeof(result),
                 "Don't play with me, what's your true age?");
    } else {
        char decade_result[128];
        float age_a_decade_ago = age - 10.0f;
        if (age_a_decade_ago < 0.0f) {
            snprintf(decade_result, sizeof(decade_result),
                     "Ten years ago, you weren't born yet; you would be born "
                     "in %.1f years.",
                     -age_a_decade_ago);
        } else {
            snprintf(decade_result, sizeof(decade_result),
                     "Ten years ago, you were %.1f years old.",
                     age_a_decade_ago);
        }

        if (age == 0.0f) {
            snprintf(result, sizeof(result),
                     "Welcome to the world, new player!<br>"
                     "Estimated birth year: %.1f<br>Current age: %.1f<br>"
                     "In %.0f, you'll be %.1f years old.<br>%s",
                     birth_year, age, next_year, next_year_age, decade_result);
        } else {
            snprintf(result, sizeof(result),
                     "Your estimated birth year is %.1f.<br>"
                     "Current age: %.1f<br>In %.0f, you'll be %.1f years old."
                     "<br>%s",
                     birth_year, age, next_year, next_year_age, decade_result);
        }
    }

    return result;
}
