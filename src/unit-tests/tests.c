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
int TEST_MessageStruct();
int TEST_verifiesAndConvertTimeInput();
int TEST_verifiesTextInput();
int TEST_dynPrioQ_Library(); 		// used to test all exposed functions in dynPrioQ library

int main() {
	// initializing TestInfo struct
	TestInfo tInfo;
	tInfo.testCount = 0;
	tInfo.failCount = 0;

	// where test calls go
	printResult(TEST_MessageStruct, "TEST_MessageStruct", &tInfo);
	printResult(TEST_verifiesAndConvertTimeInput, "TEST_verifiesAndConvertTimeInput", &tInfo);
	printResult(TEST_verifiesTextInput, "TEST_verifiesTextInput", &tInfo);
	printResult(TEST_dynPrioQ_Library, "TEST_dynPrioQ_Library", &tInfo);

	// printing final test info
	printf("\nTotal Test = %d\n", tInfo.testCount);
	printf("Passes = %d\n", tInfo.testCount - tInfo.failCount);
	printf("Fails = %d\n", tInfo.failCount);

	// returning status of all tests
	return tInfo.failCount > 0 ? 1 : 0;
}

// all test function definitions go here
int TEST_MessageStruct() {
	// struct to be tested
	Message test;

	// checks for the right variables sizes in struct
	if(sizeof(test.msg_type) != 8) { return 1; }

	if(sizeof(test.bodyFlag) != 1) { return 2; }

	if(sizeof(test.time) != 8) { return 3; }

	if(sizeof(test.msg_subject) != 500) { return 4; }

	if(sizeof(test.msg_body) != 500) { return 5; }

	// can't check overall size of struct because different 
	// compilers add different amount of padding so size will very

	return 0;
}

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

// comparison function to help TEST_dynPrioQ_Library()
int customCompare(Q_TYPE x, Q_TYPE y) {
	return (*((Message*) x)).time > (*((Message*) y)).time;
}

int TEST_dynPrioQ_Library() {	// Note: don't try to test mutex locks (code inspection is better)
	// variables for test
	time_t currTime = time(NULL);

	// testing createQ
	Q_TYPE* test = createQ(customCompare);
	if(test == NULL) {
		return 1;
	}

	// testing enqueue
	// creating test Messages
	Message* msg1 = (Message*) malloc(sizeof(Message));
	if(msg1 == NULL) {
		// testing deleteQ
		deleteQ(test);
		test = NULL;

		return 2;
	}
	msg1->time = currTime;

	Message* msg2 = (Message*) malloc(sizeof(Message));
	if(msg2 == NULL) {
		// freeing test Message
		free(msg1);
		msg1 = NULL;

		// testing deleteQ
		deleteQ(test);
		test = NULL;

		return 3;
	}
	msg2->time = currTime + 1;

	Message* msg3 = (Message*) malloc(sizeof(Message));
	if(msg3 == NULL) {
		// freeing test Messages
		free(msg1);
		msg1 = NULL;

		free(msg2);
		msg2 = NULL;

		// testing deleteQ
		deleteQ(test);
		test = NULL;

		return 4;
	}
	msg3->time = currTime + 2;

	// enqueueing test Messages
	enqueue(&test, msg3);
	if(((Message*) test[0])->time != msg3->time) {
		// freeing test Messages
		free(msg1);
		msg1 = NULL;

		free(msg2);
		msg2 = NULL;

		free(msg3);
		msg3 = NULL;

		// testing deleteQ
		deleteQ(test);
		test = NULL;

		return 5;
	}

	enqueue(&test, msg2);
	if(((Message*) test[0])->time != msg2->time) {
		// freeing test Messages
		free(msg1);
		msg1 = NULL;

		free(msg2);
		msg2 = NULL;

		free(msg3);
		msg3 = NULL;

		// testing deleteQ
		deleteQ(test);
		test = NULL;

		return 6;
	}

	enqueue(&test, msg1);
	if(((Message*) test[0])->time != msg1->time) {
		// freeing test Messages
		free(msg1);
		msg1 = NULL;

		free(msg2);
		msg2 = NULL;

		free(msg3);
		msg3 = NULL;

		// testing deleteQ
		deleteQ(test);
		test = NULL;

		return 7;
	}

	// testing peekQ
	if(((Message*) peekQ(&test)) != msg1) {
		// freeing test Messages
		free(msg1);
		msg1 = NULL;

		free(msg2);
		msg2 = NULL;

		free(msg3);
		msg3 = NULL;

		// testing deleteQ
		deleteQ(test);
		test = NULL;

		return 8;
	}

	// testing dequeue
	Message* temp = (Message*) dequeue(&test);
	if(temp == NULL) {
		// freeing test Messages
		free(msg1);
		msg1 = NULL;

		free(msg2);
		msg2 = NULL;

		free(msg3);
		msg3 = NULL;

		// testing deleteQ
		deleteQ(test);
		test = NULL;

		return 9;
	}
	if(temp->time != msg1->time) {
		// freeing test Messages
		free(msg1);
		msg1 = NULL;

		free(msg2);
		msg2 = NULL;

		free(msg3);
		msg3 = NULL;

		// testing deleteQ
		deleteQ(test);
		test = NULL;

		return 10;
	}

	temp = (Message*) dequeue(&test);
	if(temp == NULL) {
		// freeing test Messages
		free(msg1);
		msg1 = NULL;

		free(msg2);
		msg2 = NULL;

		free(msg3);
		msg3 = NULL;

		// testing deleteQ
		deleteQ(test);
		test = NULL;

		return 11;
	}
	if(temp->time != msg2->time) {
		// freeing test Messages
		free(msg1);
		msg1 = NULL;

		free(msg2);
		msg2 = NULL;

		free(msg3);
		msg3 = NULL;

		// testing deleteQ
		deleteQ(test);
		test = NULL;

		return 12;
	}

	temp = (Message*) dequeue(&test);
	if(temp == NULL) {
		// freeing test Messages
		free(msg1);
		msg1 = NULL;

		free(msg2);
		msg2 = NULL;

		free(msg3);
		msg3 = NULL;

		// testing deleteQ
		deleteQ(test);
		test = NULL;

		return 13;
	}
	if(temp->time != msg3->time) {
		// freeing test Messages
		free(msg1);
		msg1 = NULL;

		free(msg2);
		msg2 = NULL;

		free(msg3);
		msg3 = NULL;

		// testing deleteQ
		deleteQ(test);
		test = NULL;

		return 14;
	}
	temp = NULL;

	// freeing test Messages
	free(msg1);
	msg1 = NULL;

	free(msg2);
	msg2 = NULL;

	free(msg3);
	msg3 = NULL;

	// testing deleteQ
	deleteQ(test);
	test = NULL;

	return 0;
}
