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
	// testing time variables
	time_t goodTime;
	struct tm* timeInfo;
	time_t retTime;

	// good time input strings
	char testGoodTimeInputStr1[] = "t=0:00";
	goodTime = time(NULL);
	timeInfo = localtime(&goodTime);
	// the following adds zeros just to simulate the calc of the core function logic
	goodTime += (((((24 - timeInfo->tm_hour) + 0) * 60 * 60) - (timeInfo->tm_min * 60)) + (0 * 60));
	retTime = verifiesAndConvertTimeInput(testGoodTimeInputStr1);
	if((retTime - goodTime) >= 60) { return 1; } // checks that time is good with a 59s margin of error

	char testGoodTimeInputStr2[] = "t=23:59";
	goodTime = time(NULL);
	timeInfo = localtime(&goodTime);
	goodTime += (((23 - timeInfo->tm_hour) * 60 * 60) + ((59 - timeInfo->tm_min) * 60));
	retTime = verifiesAndConvertTimeInput(testGoodTimeInputStr2);
	if((retTime - goodTime) >= 60) { return 2; } // checks that time is good with a 59s margin of error

	char testGoodTimeInputStr3[] = "t=+0";
	// adds with a zero to simulate the core calc in function
	goodTime = time(NULL) + (0 * 60);
	retTime = verifiesAndConvertTimeInput(testGoodTimeInputStr3);
	if((retTime - goodTime) >= 60) { return 3; } // checks that time is good with a 59s margin of error

	char testGoodTimeInputStr4[] = "t=+9999";
	goodTime = time(NULL) + (9999 * 60);
	retTime = verifiesAndConvertTimeInput(testGoodTimeInputStr4);
	if((retTime - goodTime) >= 60) { return 4; } // checks that time is good with a 59s margin of error

	// bad time input strings
	char testBadTimeInputStr1[]  = "abcde";		// if for "t=" at beginning
	if(verifiesAndConvertTimeInput(testBadTimeInputStr1) != -1) { return 5; }

	char testBadTimeInputStr2[]  = "ab";		// if for "t=" at beginning
	if(verifiesAndConvertTimeInput(testBadTimeInputStr2) != -1) { return 6; }

	char testBadTimeInputStr3[]  = "t=5";		// if looking for length between 4 and 7
	if(verifiesAndConvertTimeInput(testBadTimeInputStr3) != -1) { return 7; }

	char testBadTimeInputStr4[]  = "t=+99999";	// if looking for length between 4 and 7
	if(verifiesAndConvertTimeInput(testBadTimeInputStr4) != -1) { return 8; }

	char testBadTimeInputStr5[]  = "t=+a";		// if after "t=+" is a digit between 0-9
	if(verifiesAndConvertTimeInput(testBadTimeInputStr5) != -1) { return 9; }

	char testBadTimeInputStr6[]  = "t=:";		// if last character is a :
	if(verifiesAndConvertTimeInput(testBadTimeInputStr6) != -1) { return 10; }

	char testBadTimeInputStr7[]  = "t=:55";		// if : isn't in the 3rd or 4th index
	if(verifiesAndConvertTimeInput(testBadTimeInputStr7) != -1) { return 11; }

	char testBadTimeInputStr8[]  = "t=222:5";	// if : isn't in the 3rd or 4th index
	if(verifiesAndConvertTimeInput(testBadTimeInputStr8) != -1) { return 12; }

	char testBadTimeInputStr9[]  = "t=a";		// if after "t=" is a digit between 0-9
	if(verifiesAndConvertTimeInput(testBadTimeInputStr9) != -1) { return 13; }

	char testBadTimeInputStr10[] = "t=20";		// if there is a :
	if(verifiesAndConvertTimeInput(testBadTimeInputStr10) != -1) { return 14; }

	char testBadTimeInputStr11[] = "t=20:0";	// if there is a 2 digits after :
	if(verifiesAndConvertTimeInput(testBadTimeInputStr11) != -1) { return 15; }

	char testBadTimeInputStr12[] = "t=2:999";	// if there is a 2 digits after :
	if(verifiesAndConvertTimeInput(testBadTimeInputStr12) != -1) { return 16; }

	char testBadTimeInputStr13[] = "t=24:00";	// if in 24hr time format
	if(verifiesAndConvertTimeInput(testBadTimeInputStr13) != -1) { return 17; }

	char testBadTimeInputStr14[] = "t=23:60";	// if in 24hr time format
	if(verifiesAndConvertTimeInput(testBadTimeInputStr14) != -1) { return 18; }

	return 0;
}

int TEST_verifiesTextInput() {
	// test struct and variables
	Message testMsg;

	// good input checks
	// checking for full buffer input
	char underMaxSize[sizeof(testMsg.msg_subject)];
	for(int i = 0; i < sizeof(underMaxSize) - 1; i++) { underMaxSize[i] = 'a'; }
	underMaxSize[sizeof(underMaxSize) - 1] = '\0';
	if(verifiesTextInput(underMaxSize, testMsg.msg_subject, sizeof(testMsg.msg_subject)) != 0
	   || strlen(underMaxSize) != strlen(testMsg.msg_subject))
	{
		return 1;
	}

	// checking if empty string works
	char emptyStr[] = "";
	if(verifiesTextInput(emptyStr, testMsg.msg_subject, sizeof(testMsg.msg_subject)) != 0
	   || strlen(emptyStr) != strlen(testMsg.msg_subject))
	{
		return 2;
	}

	// normal input test
	char normalStr[] = "tea alarm!!!";
	if(verifiesTextInput(normalStr, testMsg.msg_subject, sizeof(testMsg.msg_subject)) != 0
	   || strlen(normalStr) != strlen(testMsg.msg_subject))
	{
		return 3;
	}

	// bad input checks
	// checking max input size
	char sizeCheckTest[sizeof(testMsg.msg_subject) + 1];
	for(int i = 0; i < sizeof(sizeCheckTest) - 1; i++) { sizeCheckTest[i] = 'a'; }
	sizeCheckTest[sizeof(sizeCheckTest) - 1] = '\0';
	if(verifiesTextInput(sizeCheckTest, testMsg.msg_subject, sizeof(testMsg.msg_subject)) != -1) {
		return 4;
	}

	// checking for single quote in input
	if(verifiesTextInput("'", testMsg.msg_subject, sizeof(testMsg.msg_subject)) != -1) {
		return 5;
	}

	return 0;
}
