#ifndef MENU_H
#define MENU_H

#include "model.h"

int findAccountIndex(Bank* db, int count, char* acc_name);
void insertAccount(Bank** db, int* count, int* capacity);
void showPersonalInfo(Bank* db, int count);
void changePassword(Bank* db, int count);
void editAccount(Bank* db, int count);
void deleteAccount(Bank** db, int*count,int*capacity);
void showAllAccounts(Bank* db, int count);

#endif