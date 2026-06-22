#define _CRT_SECURE_NO_WARNINGS
#include "util.h"

void clearBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

int readString(char* buffer, int size, const char* prompt) {
    printf("%s", prompt);
    if (fgets(buffer, size, stdin) == NULL) return 0;

    if (buffer[0] == '\n') {
        printf("[ERROR] Input cannot be empty!\n");
        return 0;
    }

    if (strchr(buffer, '\n') == NULL) {
        printf("[ERROR] Input exceeds maximum character limit!\n");
        clearBuffer();
        return 0;
    }

    if (strchr(buffer, ' ') != NULL) {
        printf("[ERROR] Spaces are strictly not allowed!\n");
        return 0;
    }
    buffer[strcspn(buffer, "\n")] = '\0';

    return 1;
}

int getValidInt(const char* prompt) {
    char temp[20];
    while (1) {
        if (!readString(temp, sizeof(temp), prompt)) continue;
        int n = atoi(temp);
        if (n <= 0) {
            printf("Input need to be bigger than zero\n");
            continue;
        }
        char* endptr;
        int val = (int)strtol(temp, &endptr, 10);
        if (*endptr != '\0') {
            printf("[ERROR] Only pure numbers are allowed!\n");
            continue;
        }
        return val;
    }
}

void generateRandomPassword(char* buffer) {
    const char charset[] = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789!@#$%^&*()_+-=[]{}|;:,.<>?";
    int charset_size = sizeof(charset) - 1;

    for (int i = 0; i < 10; i++) {
        buffer[i] = charset[rand() % charset_size];
    }
    buffer[10] = '\0'; 
}

int isPasswordValid(const char* pw) {
    if (strlen(pw) != 10) {
        printf("[ERROR] Password MUST consist of exactly 10 characters!\n");
        return 0;
    }
    for (int i = 0; i < 10; i++) {
        if (isspace((unsigned char)pw[i])) {
            printf("[ERROR] Password cannot contain spaces!\n");
            return 0;
        }
    }
    return 1;
}

int isAccountValid(const char* acc) {
    if (strlen(acc) > 28) {
        printf("[ERROR] Account name maximum length is 28 characters!\n");
        return 0;
    }
    for (int i = 0; acc[i] != '\0'; i++) {
        if (!isalnum((unsigned char)acc[i]) && acc[i] != '.' && acc[i] != '-' && acc[i] != '_') {
            printf("[ERROR] Character '%c' is not allowed in account names!\n", acc[i]);
            return 0;
        }
    }
    return 1;
}

