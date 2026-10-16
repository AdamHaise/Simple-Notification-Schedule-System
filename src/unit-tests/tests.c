#include <stdio.h>

// libraries to test
#include "../libraries/InputSanitizer.h"
#include "../libraries/Message.h"
#include "../libraries/dynPrioQ.h"

/*
 * format for test functions:
 * - they must return a int of 0 or n (where n > 0 and represents the fail point in the test function)
 * 	- 0 for pass
 * 	- n for fail
 * - function name must start with TEST_ then followed by name
 *   of the function to be tested
 * - there will be no arguments for the test function themselves
 *
 * Example)
 * 	int TEST_originalFunctionName();
 */

// all test function declaration here
int TEST_verifiesTextInput();

// struct for keeping track of test info
typedef struct {
	int testCount;
	int failCount;
} TestInfo;

// display output function for current function test return
void printResult(int status, char functionName[], TestInfo* tInfo) {
	tInfo->testCount++;
	if(status == 0) {
		printf("[ OK ] func: %s\n", functionName);
	} else {
		printf("[ FAIL ] func: %s | Error code: %d\n", functionName, status);
		tInfo->failCount++;
	}
}

int main() {
	// initializing TestInfo struct
	TestInfo tInfo;
	tInfo.testCount = 0;
	tInfo.failCount = 0;

	// where test calls go
	printResult(TEST_verifiesTextInput(), "TEST_verifiesTextInput", &tInfo);

	// printing final test info
	printf("\nTotal Test = %d\n", tInfo.testCount);
	printf("Passes = %d\n", tInfo.testCount - tInfo.failCount);
	printf("Fails = %d\n", tInfo.failCount);

	// returning status of all tests
	return tInfo.failCount > 0 ? 1 : 0;
}

// all test function definitions go here
int TEST_verifiesTextInput() {
	Message testMsg;

	if(verifiesTextInput("'", testMsg.msg_subject, sizeof(testMsg.msg_subject)) != -1) {
		return 1;
	}

	// ADD MORE TESTS

	return 0;
}
