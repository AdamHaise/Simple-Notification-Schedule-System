#include "InputSanitizer.h"

time_t cleanAndConvertTimeInput(char* input) {
	// clean input string


	// convert input string to time_t value


	return 0;
}

void cleanTextInput(char* input, char msgTextBuffer[]) {
	// clean input string

	// < REMOVE TESTING CODE LATER > start
	int i;
	for(i = 0; i < strlen(input); i++) {
		msgTextBuffer[i] = input[i];
	}
	msgTextBuffer[i] = '\0';
	// < REMOVE TESTING CODE LATER > end
}
