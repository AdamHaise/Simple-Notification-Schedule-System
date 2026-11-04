#ifndef TESTHELPER_H
#define TESTHELPER_H

// Standard C Libraries
#include <stdio.h>
#include <unistd.h>
#include <string.h>

// Struct for keeping track of test info
typedef struct {
	int testCount;
	int failCount;
} TestInfo;

// Function Declarations
void printResult(int (*func)(), char functionName[], TestInfo* tInfo);

#endif
