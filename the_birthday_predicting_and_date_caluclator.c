#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

int main(void) {
    // 1. SOCKET SETUP: Listen on http://127.0.0.1:8080
    int server_fd = socket(AF_INET, SOCK_STREAM, 0);
    int opt = 1;
    setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    struct sockaddr_in addr = {
        .sin_family = AF_INET,
        .sin_port = htons(8080),
        .sin_addr.s_addr = INADDR_ANY
    };
    bind(server_fd, (struct sockaddr *)&addr, sizeof(addr));
    listen(server_fd, 5);
    printf("Server ready! Open http://127.0.0.1:8080 in Opera\n");

    while (1) {
        int client = accept(server_fd, NULL, NULL);
        char req[1024] = {0};
        read(client, req, sizeof(req) - 1);

        // 2. URL INPUT PARSER (Replaces terminal scanf)
        float date = 2026.0f;
        int age = 14;
        char *query = strstr(req, "date=");
        if (query) {
            sscanf(query, "date=%f&age=%d", &date, &age);
        }

        // --- YOUR FIXED NOTEBOOK MATH ---
        int my_BD = (int)date - age;
        float my_current_age = date - my_BD;
        float next_year = 1.0f + date;
        float my_next_year_age = 1.0f + my_current_age;

        char result_text[512];
        if (age == 0) {
            snprintf(result_text, sizeof(result_text),
                     "Welcome to the world, new player!<br>Current age: %.1f<br>In %.0f, I'll be %.1f years old.",
                     my_current_age, next_year, my_next_year_age);
        } else if (age < 0) {
            snprintf(result_text, sizeof(result_text),
                     "Don't play with me, what's your true age?");
        } else {
            snprintf(result_text, sizeof(result_text),
                     "My original birth year is %d.<br>Current age: %.1f<br>In %.0f, I'll be %.1f years old.",
                     my_BD, my_current_age, next_year, my_next_year_age);
        }

        // 3. FILE READER: Load your HTML/CSS styling file
        char html_template[4096] = {0};
        FILE *f = fopen("/storage/emulated/0/my_code/decoration_of_my_birthday_predictor.html", "r");
        if (f) {
            fread(html_template, 1, sizeof(html_template) - 1, f);
            fclose(f);
        } else {
            snprintf(html_template, sizeof(html_template), "<h3>Could not open HTML file!</h3>");
        }

        // 4. TEMPLATE INJECTOR & HTTP REPLY
        char date_str[32], age_str[32], body[8192], header[256];
        snprintf(date_str, sizeof(date_str), "%.1f", date);
        snprintf(age_str, sizeof(age_str), "%d", age);
        snprintf(body, sizeof(body), html_template, date_str, age_str, result_text);

        snprintf(header, sizeof(header),
                 "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\nContent-Length: %zu\r\nConnection: close\r\n\r\n",
                 strlen(body));

        write(client, header, strlen(header));
        write(client, body, strlen(body));
        close(client);
    }
    return 0;
}
