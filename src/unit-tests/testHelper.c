#include "testHelper.h"

// functions and variables for turning off and on stdout and stderr
static int STDOUT_SAVE = 0;
static int STDERR_SAVE = 0;

static void output_OFF() {
	// close stdout
	STDOUT_SAVE = dup(STDOUT_FILENO);
	close(STDOUT_FILENO);

	// close stderr
	STDERR_SAVE = dup(STDERR_FILENO);
	close(STDERR_FILENO);
}

static void output_ON() {
	// reopen stderr
	dup2(STDERR_SAVE, STDERR_FILENO);
	close(STDERR_SAVE);

	// reopen stdout
	dup2(STDOUT_SAVE, STDOUT_FILENO);
	close(STDOUT_SAVE);
}

// display output function for showing current function test return value
void printResult(int (*func)(), char functionName[], TestInfo* tInfo) {
	// calling function
	output_OFF();
	int status = func();
	output_ON();

	// status output
	tInfo->testCount++;
	if(status == 0) {
		printf("[ OK ] func: %s\n", functionName);
	} else {
		printf("[ FAIL ] func: %s | Error code: %d\n", functionName, status);
		tInfo->failCount++;
	}
}
