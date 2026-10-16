#include "InputSanitizer.h"

time_t verifiesAndConvertTimeInput(char* input) {
	// checks if the time is incased in <>
	if(input[0] != '<' || input[strlen(input) - 1] != '>' || strlen(input) <= 2) {
		fprintf(
			stderr,
			"You need to include a time for notification!!!\n\n"
			"ex) <16:00>, <5:00>, <+5>\n"
		);
		return -1;
	}

	// checks if the input is in the correct format
	// examples) <16:00>, <5:00>, <+5>
	// Note: the +n format will only be in minutes
	if(strlen(input) != 5 || strlen(input) != 4 || strlen(input) != 2) {
		fprintf(
			stderr,
			"Incorrect time format!!!\n\n"
			"ex) <16:00>, <5:00>, <+5>\n"
		);
		return -1;
	}

	//check to make sure that the inner part of the <> has only +, :, and 0-9 numbers

	// convert input string to time_t value

	return 0;
}

int verifiesTextInput(char* input, char msgTextBuffer[], size_t bufferSize) {
	// checks if the input string can fit in the msgTextBuffer buffer
	if((strlen(input) + 1) > bufferSize) {
		fprintf(
			stderr,
			"Input has to be at most %zu characters!!!\n",
			bufferSize - 1 // minus one to allow the \0 character
		);
		return -1;
	}

	// copies input to msgTextBuffer while checking for a single quote
	int i;
	for(i = 0; i < strlen(input); i++) {
		if(input[i] == '\'') {
			fprintf(stderr, "Input text can't have a < ' > single quote character in it!!!\n");
			return -1;
		}
		msgTextBuffer[i] = input[i];
	}
	msgTextBuffer[i] = '\0';
	return 0;
}
