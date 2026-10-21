#include "testHelper.h"

// libraries to test
#include "../libraries/InputSanitizer.h"
#include "../libraries/Message.h"
#include "../libraries/dynPrioQ.h"

/*
 * Format for test functions:
 * - They must return a int of 0 or n (where n > 0 and represents the fail point in the test function)
 * 	- 0 for pass
 * 	- n for fail
 * - Function name must start with TEST_ then followed by name
 *   of the function to be tested
 * - There will be no arguments for the test function themselves
 * - The test function must start by calling output_OFF() and must end by calling output_ON()
 *
 * Example of function declaration)
 * 	int TEST_originalFunctionName();
 *
 * Example of function definition)
 * 	int TEST_originalFunctionName() {
 * 		output_OFF();
 *
 * 		// some code here
 *		// if error: 
 *		// 	output_ON()
 *		// 	return n
 *
 * 		output_ON();
 * 		return 0;
 * 	}
 */

// all test function declaration here
int TEST_verifiesAndConvertTimeInput();
int TEST_verifiesTextInput();

int main() {
	// initializing TestInfo struct
	TestInfo tInfo;
	tInfo.testCount = 0;
	tInfo.failCount = 0;

	// where test calls go
	printResult(TEST_verifiesAndConvertTimeInput, "TEST_verifiesAndConvertTimeInput", &tInfo);
	printResult(TEST_verifiesTextInput, "TEST_verifiesTextInput", &tInfo);

	// printing final test info
	printf("\nTotal Test = %d\n", tInfo.testCount);
	printf("Passes = %d\n", tInfo.testCount - tInfo.failCount);
	printf("Fails = %d\n", tInfo.failCount);

	// returning status of all tests
	return tInfo.failCount > 0 ? 1 : 0;
}

// all test function definitions go here
int TEST_verifiesAndConvertTimeInput() {
	char testTimeInputStr1[] = "";
	char testTimeInputStr2[] = "";

	return 0;
}

int TEST_verifiesTextInput() {
	Message testMsg;

	if(verifiesTextInput("'", testMsg.msg_subject, sizeof(testMsg.msg_subject)) != -1) {
		return 1;
	}

	// ADD MORE TESTS

	return 0;
}
