#include "testHelper.h"

// libraries to test
#include "../libraries/Message.h"
#include "../libraries/InputSanitizer.h"
#include "../libraries/dynPrioQ.h"
#include "../frontend/MessageSender.h"
#include "../backend/MessageReciever.h"

/*
 * Format for test functions:
 *
 * - They must return a int of 0 or n (where n > 0 and represents the fail point in the test function)
 * 	- 0 for pass
 * 	- n for fail
 *
 * - Function name must start with TEST_ then followed by name
 *   of the function to be tested
 *
 * - There will be no arguments for the test function themselves
 *
 * Example of function declaration)
 * 	int TEST_originalFunctionName();
 *
 * Example of function definition)
 * 	int TEST_originalFunctionName() {
 * 		// some test code
 *		if(error) { 
 *			return n;
 *		}
 *
 * 		return 0;
 * 	}
 */

// all test function declaration here
int TEST_MessageStruct();
int TEST_verifiesAndConvertTimeInput();
int TEST_verifiesTextInput();
int TEST_dynPrioQ_Library(); 		// used to test all exposed functions in dynPrioQ library
int TEST_messageBuilder();
int TEST_messageQueueGenerator(); 	// creates both a system V queue and /tmp/ key file for queue
int TEST_sendMessage();			// uses both system V queue and /tmp/ key file
int TEST_get_IPC_msgQID();		// uses and closes the system V queue and /tmp/ key file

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
	printResult(TEST_messageBuilder, "TEST_messageBuilder", &tInfo);
	printResult(TEST_messageQueueGenerator, "TEST_messageQueueGenerator", &tInfo);
	printResult(TEST_sendMessage, "TEST_sendMessage", &tInfo);
	printResult(TEST_get_IPC_msgQID, "TEST_get_IPC_msgQID", &tInfo);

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
	int numOfTestMsgs = 11;

	// testing createQ
	Q_TYPE* test = createQ(customCompare);
	if(test == NULL) {
		return 1;
	}

	// creating test Messages
	Message* msgs[numOfTestMsgs];
	int count = 0;
	for(int i = 0; i < numOfTestMsgs; i++) {
		msgs[i] = (Message*) malloc(sizeof(Message));
		if(msgs[i] == NULL) {
			count = i + 1;
			break;
		}
		msgs[i]->time = currTime + i;
	}
	if(count > 0) {
		deleteQ(test);
		test = NULL;
		for(int i = 0; i < count; i++) {
			free(msgs[i]);
			msgs[i] = NULL;
		}
		return 2;
	}

	// testing enqueue with test Messages
	for(int i = numOfTestMsgs - 1; i >= 0; i--) {
		enqueue(&test, msgs[i]);
		if(((Message*) test[0])->time != msgs[i]->time) {
			deleteQ(test);
			test = NULL;
			// not freeing all msgs here because deleteQ frees the enqueued ones in deleteQ()
			for(int j = 0; j < i; j++) {
				free(msgs[j]);
			}
			// but still setting all values in msgs to null to prevent use after free issues
			for(int j = 0; j < numOfTestMsgs; j++) {
				msgs[j] = NULL;
			}
			return 3;
		}
	}

	// testing peekQ
	if(((Message*) peekQ(&test)) != msgs[0]) {
		deleteQ(test);
		test = NULL;
		for(int i = 0; i < numOfTestMsgs; i++) { // msgs freed in deleteQ
			msgs[i] = NULL;
		}
		return 4;
	}

	// testing dequeue
	for(int i = 0; i < numOfTestMsgs; i++) {
		Message* temp = (Message*) dequeue(&test);
		if(temp == NULL) {
			free(temp);
			temp = NULL;
			deleteQ(test);
			test = NULL;
			// msgs freed in deleteQ and all dequeued msgs were freed
			for(int i = 0; i < numOfTestMsgs; i++) {
				msgs[i] = NULL;
			}
			return 5;
		}
		if(temp->time != msgs[i]->time) {
			free(temp);
			temp = NULL;
			deleteQ(test);
			test = NULL;
			// msgs freed in deleteQ and all dequeued msgs were freed
			for(int i = 0; i < numOfTestMsgs; i++) {
				msgs[i] = NULL;
			}
			return 6;
		}
		free(temp);
		temp = NULL;
	}
	for(int i = 0; i < numOfTestMsgs; i++) {
		msgs[i] = NULL;
	}

	// testing deleteQ
	deleteQ(test);
	test = NULL;

	return 0;
}

int TEST_messageBuilder() {
	Message testGoodMsg;

	// good message test
	char* testGoodInputs[4];
	testGoodInputs[1] = "t=+1";
	testGoodInputs[2] = "tea alarm";
	testGoodInputs[3] = "tea is done brewing!!!";

	if(messageBuilder(&testGoodMsg, 4, testGoodInputs) != 0) 	       	       { return 1; }
	else if(testGoodMsg.time < time(NULL) || testGoodMsg.time > (time(NULL) + 60)) { return 2; }
	else if(strcmp(testGoodMsg.msg_subject, testGoodInputs[2]) != 0) 	       { return 3; }
	else if(strcmp(testGoodMsg.msg_body, testGoodInputs[3]) != 0) 	       	       { return 4; }

	// bad message tests
	Message testBadMsg;
	char* testBadInputs[4];
	testBadInputs[1] = "t=+a";
	testBadInputs[2] = "single ' quote";
	testBadInputs[3] = "single ' quote";

	// testing if it fails on time input
	if(messageBuilder(&testBadMsg, 4, testBadInputs) != -1) { return 5; }

	// testing if it fails when verifying subject
	testBadInputs[1] = "t=+1";
	if(messageBuilder(&testBadMsg, 4, testBadInputs) != -1) { return 6; }

	// testing if it fails when verifying body
	testBadInputs[2] = "good now";
	if(messageBuilder(&testBadMsg, 4, testBadInputs) != -1) { return 7; }

	return 0;
}

int TEST_messageQueueGenerator() {
	// cleaning up message queue key /tmp/ file if there is one
	remove("/tmp/Simple-Notification-Schedule-System-Unique-MSGQ-File");

	// testing for any failure within messageQueueGenerator()
	bool test = true;
	int msqid;
	if((msqid = messageQueueGenerator(&test)) == -1) {
		return 2;
	}

	// checking if the message queue key /tmp/ file was created
	if(access("/tmp/Simple-Notification-Schedule-System-Unique-MSGQ-File", F_OK) == -1) {
		return 3;
	}

	// generating the matching message queue key
	key_t key;
	if((key = ftok("/tmp/Simple-Notification-Schedule-System-Unique-MSGQ-File", 7777)) == -1) {
		return 4;
	}

	// checking if the message queue exists and that the msqid matches
	if(msgget(key, 0) != msqid) {
		return 5;
	}

	return 0;
}

int TEST_sendMessage() {
	// getting the key for the already open message queue
	key_t key;
	if((key = ftok("/tmp/Simple-Notification-Schedule-System-Unique-MSGQ-File", 7777)) == -1) {
		return 1;
	}

	// geting the message queue id
	int msqid;
	if((msqid = msgget(key, 0)) == -1) {
		return 2;
	}

	// testing sendMessage() call
	Message testMsg;
	testMsg.msg_type = 1;
	testMsg.bodyFlag = true;
	testMsg.time = time(NULL);
	strcpy(testMsg.msg_subject, "tea alert");
	strcpy(testMsg.msg_body, "tea is done brewing");

	if(sendMessage(msqid, &testMsg) == -1) {
		return 3;
	}

	// taking out the message from the queue to make sure its correct
	Message msgCopy;
	if(msgrcv(msqid, &msgCopy, sizeof(msgCopy), 1, 0) == -1)   { return 4; }
	if(msgCopy.msg_type != testMsg.msg_type) 		  { return 5; }
	if(msgCopy.bodyFlag != testMsg.bodyFlag) 		  { return 6; }
	if(msgCopy.time != testMsg.time) 			  { return 7; }
	if(strcmp(msgCopy.msg_subject, testMsg.msg_subject) != 0) { return 8; }
	if(strcmp(msgCopy.msg_body, testMsg.msg_body) != 0) 	  { return 9; }

	return 0;
}

int TEST_get_IPC_msgQID() {
	// getting the key for the already open message queue
	key_t key;
	if((key = ftok("/tmp/Simple-Notification-Schedule-System-Unique-MSGQ-File", 7777)) == -1) {
		return 1;
	}

	// geting the message queue id
	int testMsqid;
	if((testMsqid = msgget(key, 0)) == -1) {
		return 2;
	}

	// testing the get_IPC_msgQID() for errors
	int msqid;
	if((msqid = get_IPC_msgQID()) == -1) {
		return 3;
	}

	// checking if msqid matches
	if(testMsqid != msqid) {
		return 4;
	}

	// destory message queue
	if(msgctl(testMsqid, IPC_RMID, NULL) == -1) {
		return 5;
	}

	// cleaning up message queue key /tmp/ file
	if(remove("/tmp/Simple-Notification-Schedule-System-Unique-MSGQ-File") == -1) {
		return 6;
	}

	return 0;
}
