#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "model.h"
#include "util.h"
#include "menu.h"

int main() {
    srand((unsigned int)time(NULL));

    int capacity = 2;
    int count = 0;

    Bank* db = (Bank*)calloc(capacity, sizeof(Bank));
    if (db == NULL) {
        printf("Initial memory allocation failed!\n");
        return 1;
    }

    printf(" WELCOME TO THE DYNAMIC BANKING SYSTEM \n");
    printf(">> Base memory allocated for 2 slots.\n\n");

    int initial_n = getValidInt("How many accounts do you want to input for initialization? ");



    for (int i = 0; i < initial_n; i++) {
        printf("\n--- Initializing Account %d of %d ---\n", i + 1, initial_n);
        insertAccount(&db, &count, &capacity);
    }

    while (1) {
        printf("\n1) Add New Account\n");
        printf("2) Personal Information\n");
        printf("3) Change Password\n");
        printf("4) Edit Account\n");
        printf("5) Delete Account\n");
        printf("6) Show All Accounts\n");
        printf("-1) Exit System\n");

        int menu = getValidInt("Select Menu: ");

        switch (menu) {
        case 1:
            printf("\n--- Adding 1 New Account ---\n");
            insertAccount(&db, &count, &capacity);
            break;
        case 2: showPersonalInfo(db, count); break;
        case 3: changePassword(db, count); break;
        case 4: editAccount(db, count); break;
        case 5: deleteAccount(&db, &count, &capacity); break;
        case 6: showAllAccounts(db, count); break;
        case -1:
            printf("\nShutting down system... Freeing RAM.\n");
            free(db); 
            printf("System terminated securely.\n");
            return 0;
        default:
            printf("Menu not available!\n");
            break;
        }
    }
    return 0;
}

