#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "menu.h"
#include "util.h"

int findAccountIndex(Bank* db, int count, char* acc_name) {
    for (int i = 0; i < count; i++) {
        if (strcmp(db[i].acc, acc_name) == 0) {
            return i;
        }
    }
    return -1; 
}

void insertAccount(Bank** db, int* count, int* capacity) {
    if (*count >= *capacity) {
        int new_capacity = *capacity + 5; 

        Bank* temp = (Bank*)realloc(*db, new_capacity * sizeof(Bank));
        if (temp == NULL) {
            printf("[FATAL ERROR] Memory allocation failed! Not enough RAM.\n");
            return;
        }
        *db = temp;
        memset(*db + *capacity, 0, 5 * sizeof(Bank));
        *capacity = new_capacity;
        printf(">> [SYSTEM] Array Full! Capacity automatically INCREASED by 5 to %d elements.\n", *capacity);
    }

    char tempAcc[30];
    while (1) {
        if (!readString(tempAcc, sizeof(tempAcc), "Enter New Account Name: ")) continue;
        if (!isAccountValid(tempAcc)) continue;

        if (findAccountIndex(*db, *count, tempAcc) != -1) {
            printf("[WARNING] Account '%s' already exists! Please use a unique name.\n", tempAcc);
            continue;
        }
        break;
    }

    strcpy((*db)[*count].acc, tempAcc);
    generateRandomPassword((*db)[*count].pw);

    printf("--> [SUCCESS] Account created! Your Random Password is: %s\n", (*db)[*count].pw);
    (*count)++;
}

void showPersonalInfo(Bank* db, int count) {
    char target[30];
    if (!readString(target, sizeof(target), "Enter Account Name to view info: ")) return;

    int idx = findAccountIndex(db, count, target);
    if (idx == -1) {
        printf("[ERROR] Account not found!\n");
    }
    else {
        printf("\n--- PERSONAL INFO ---\n");
        printf("Account  : %s\n", db[idx].acc);
        printf("Password : %s\n", db[idx].pw);
    }
}

void changePassword(Bank* db, int count) {
    char target[30], new_pw1[20], new_pw2[20];
    if (!readString(target, sizeof(target), "Enter Your Account Name: ")) return;

    int idx = findAccountIndex(db, count, target);
    if (idx == -1) {
        printf("[ERROR] Account not found!\n");
        return;
    }

    while (1) {
        if (!readString(new_pw1, sizeof(new_pw1), "Enter New Password (Exactly 10 characters): ")) continue;
        if (!isPasswordValid(new_pw1)) continue;

        if (!readString(new_pw2, sizeof(new_pw2), "Confirm New Password: ")) continue;

        if (strcmp(new_pw1, new_pw2) != 0) {
            printf("[ERROR] Confirmation password DOES NOT MATCH! Please start over.\n\n");
            continue;
        }
        break;
    }

    strcpy(db[idx].pw, new_pw1);
    printf("--> [SUCCESS] Password updated successfully!\n");
}

void editAccount(Bank* db, int count) {
    char target[30], new_acc[30];
    if (!readString(target, sizeof(target), "Enter OLD Account Name: ")) return;

    int idx = findAccountIndex(db, count, target);
    if (idx == -1) {
        printf("[ERROR] Old account not found!\n");
        return;
    }

    while (1) {
        if (!readString(new_acc, sizeof(new_acc), "Enter NEW Account Name: ")) continue;
        if (!isAccountValid(new_acc)) continue;

        if (findAccountIndex(db, count, new_acc) != -1) {
            printf("[WARNING] Account '%s' is already taken!\n", new_acc);
            continue;
        }
        break;
    }

    strcpy(db[idx].acc, new_acc);
    printf("--> [SUCCESS] Account name changed to '%s'. Old password retained.\n", db[idx].acc);
}

void deleteAccount(Bank** db, int* count, int* capacity) {
    char target[30];
    if (!readString(target, sizeof(target), "Enter Account Name to DELETE: ")) return;

    int idx = findAccountIndex(*db, *count, target);
    if (idx == -1) {
        printf("[ERROR] Account not found!\n");
        return;
    }

    for (int i = idx; i < *count - 1; i++) {
        (*db)[i] = (*db)[i + 1];
    }

    memset(&(*db)[*count - 1], 0, sizeof(Bank));
    (*count)--;
    printf("--> [SUCCESS] Account '%s' physically deleted.\n", target);

    if (*capacity - *count > 6) {
        int new_capacity = *capacity - 5; 

        Bank* temp = (Bank*)realloc(*db, new_capacity * sizeof(Bank));
        if (temp != NULL) {
            *db = temp;
            *capacity = new_capacity;
            printf(">> [SYSTEM] More than 6 empty slots detected. Capacity SHRUNK by 5 elements to %d.\n", *capacity);
        }
    }
}


void showAllAccounts(Bank* db, int count) {
    printf("\nBANK ACCOUNT LIST\n");
    printf("%-5s | %-28s | %-12s\n", "NO", "ACCOUNT NAME", "PASSWORD");
    printf("---------------------------------------------------\n");

    for (int i = 0; i < count; i++) {
        printf("%-5d | %-28s | %-12s\n", i + 1, db[i].acc, db[i].pw);
    }

    if (count == 0) {
        printf(" (No accounts registered) \n");
    }
}

