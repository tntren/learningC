#include <stdio.h>
#include <string.h>

int main(void) {
    char name[] = "tntrent";

    if (strlen(name) >= 3) {
        printf("length: %zu\n", strlen(name));
    } else {
        printf("too short of a name\n");
        return 1;
    }

    char msg[64];

    if (!strcmp(name, "tntrent")) {
        snprintf(msg, sizeof(msg), "Welcome, %s! You are an admin!", name);
    } else {
        snprintf(msg, sizeof(msg), "Welcome, %s!", name);
    }

    printf("%s\n", msg);

    return 0;
}