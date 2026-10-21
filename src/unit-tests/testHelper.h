#ifndef TESTHELPER_H
#define TESTHELPER_H

#include <stdio.h>
#include <unistd.h>

// struct for keeping track of test info
typedef struct {
	int testCount;
	int failCount;
} TestInfo;

void printResult(int (*func)(), char functionName[], TestInfo* tInfo);

#endif
