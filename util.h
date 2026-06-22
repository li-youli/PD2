#ifndef UTIL_H
#define UTIL_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

void clearBuffer();
int readString(char* buffer, int size, const char* prompt);
int getValidInt(const char* prompt);
void generateRandomPassword(char* buffer);
int isPasswordValid(const char* pw);
int isAccountValid(const char* acc);

#endif