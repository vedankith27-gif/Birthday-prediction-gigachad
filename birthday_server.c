#include <arpa/inet.h>
#include <errno.h>
#include <math.h>
#include <netinet/in.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

#define SERVER_PORT 8080
#define REQUEST_SIZE 8192
#define HTML_PATH "Birthday_predicting_gigachad.html"

const char *calculate_birthday(float date, float age);

static int send_all(int client, const char *data, size_t length) {
    size_t sent = 0;
    while (sent < length) {
        ssize_t result = send(client, data + sent, length - sent, 0);
        if (result < 0 && errno == EINTR) {
            continue;
        }
        if (result <= 0) {
            return -1;
        }
        sent += (size_t)result;
    }
    return 0;
}

static void respond(int client, const char *status, const char *content_type,
                    const char *body, size_t body_length) {
    char header[512];
    int header_length = snprintf(
        header, sizeof(header),
        "HTTP/1.1 %s\r\n"
        "Content-Type: %s; charset=utf-8\r\n"
        "Content-Length: %zu\r\n"
        "X-Content-Type-Options: nosniff\r\n"
        "Connection: close\r\n\r\n",
        status, content_type, body_length);

    if (header_length > 0 && (size_t)header_length < sizeof(header)) {
        send_all(client, header, (size_t)header_length);
        send_all(client, body, body_length);
    }
}

static void serve_html(int client) {
    FILE *file = fopen(HTML_PATH, "rb");
    if (file == NULL) {
        const char message[] =
            "Could not open " HTML_PATH ". Run the server from the project folder.";
        respond(client, "500 Internal Server Error", "text/plain", message,
                sizeof(message) - 1);
        return;
    }

    if (fseek(file, 0, SEEK_END) != 0) {
        fclose(file);
        const char message[] = "Could not read the website file.";
        respond(client, "500 Internal Server Error", "text/plain", message,
                sizeof(message) - 1);
        return;
    }

    long file_size = ftell(file);
    if (file_size < 0 || fseek(file, 0, SEEK_SET) != 0) {
        fclose(file);
        const char message[] = "Could not read the website file.";
        respond(client, "500 Internal Server Error", "text/plain", message,
                sizeof(message) - 1);
        return;
    }

    char *html = malloc((size_t)file_size);
    if (html == NULL) {
        fclose(file);
        const char message[] = "Not enough memory to serve the website.";
        respond(client, "500 Internal Server Error", "text/plain", message,
                sizeof(message) - 1);
        return;
    }

    size_t bytes_read = fread(html, 1, (size_t)file_size, file);
    int read_error = ferror(file);
    fclose(file);
    if (read_error || bytes_read != (size_t)file_size) {
        free(html);
        const char message[] = "Could not read the website file.";
        respond(client, "500 Internal Server Error", "text/plain", message,
                sizeof(message) - 1);
        return;
    }

    respond(client, "200 OK", "text/html", html, bytes_read);
    free(html);
}

static void handle_request(int client, char *request) {
    char method[8];
    char target[2048];
    if (sscanf(request, "%7s %2047s", method, target) != 2) {
        const char message[] = "Bad request.";
        respond(client, "400 Bad Request", "text/plain", message,
                sizeof(message) - 1);
        return;
    }

    if (strcmp(method, "GET") != 0) {
        const char message[] = "Only GET requests are supported.";
        respond(client, "405 Method Not Allowed", "text/plain", message,
                sizeof(message) - 1);
        return;
    }

    if (strcmp(target, "/") == 0 || strcmp(target, "/index.html") == 0) {
        serve_html(client);
        return;
    }

    if (strncmp(target, "/calculate?", sizeof("/calculate?") - 1) == 0) {
        float date;
        float age;
        const char *query = target + sizeof("/calculate?") - 1;
        char trailing;
        if (sscanf(query, "date=%f&age=%f%c", &date, &age, &trailing) != 2 ||
            !isfinite(date) || !isfinite(age) ||
            date < 1.0f || date > 9999.0f ||
            age < -999 || age > 999) {
            const char message[] = "Please enter a valid year and age.";
            respond(client, "400 Bad Request", "text/plain", message,
                    sizeof(message) - 1);
            return;
        }

        const char *result = calculate_birthday(date, age);
        respond(client, "200 OK", "text/html", result, strlen(result));
        return;
    }

    const char message[] = "Not found.";
    respond(client, "404 Not Found", "text/plain", message,
            sizeof(message) - 1);
}

int main(void) {
    int server = socket(AF_INET, SOCK_STREAM, 0);
    if (server < 0) {
        perror("Could not create server socket");
        return 1;
    }

    int reuse_address = 1;
    if (setsockopt(server, SOL_SOCKET, SO_REUSEADDR, &reuse_address,
                   sizeof(reuse_address)) < 0) {
        perror("Could not configure server socket");
        close(server);
        return 1;
    }

    struct sockaddr_in address = {
        .sin_family = AF_INET,
        .sin_port = htons(SERVER_PORT),
        .sin_addr.s_addr = htonl(INADDR_ANY)
    };

    if (bind(server, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("Could not use port 8080");
        close(server);
        return 1;
    }

    if (listen(server, 16) < 0) {
        perror("Could not start listening");
        close(server);
        return 1;
    }

    printf("Birthday Predictor running on port %d.\n", SERVER_PORT);
    printf("Open http://localhost:%d on this device.\n", SERVER_PORT);
    printf("On the same Wi-Fi, use this device's IP address and port %d.\n",
           SERVER_PORT);
    fflush(stdout);

    for (;;) {
        int client = accept(server, NULL, NULL);
        if (client < 0) {
            if (errno == EINTR) {
                continue;
            }
            perror("Could not accept connection");
            continue;
        }

        char request[REQUEST_SIZE];
        ssize_t received = recv(client, request, sizeof(request) - 1, 0);
        if (received > 0) {
            request[received] = '\0';
            handle_request(client, request);
        }
        close(client);
    }
}
