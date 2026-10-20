#include "InputSanitizer.h"

time_t verifiesAndConvertTimeInput(char* input) {
	// checks if the time has t= at the beginning
	// and makes sure that its not empty and with in the character limit
	// ex: t=HH:MM == 7 characters
	// Note: character limit checked this way results in a t=+9999 max == about 6.94 days
	if(input[0] != 't' || input[1] != '=' || strlen(input) <= 2) {
		fprintf(
			stderr,
			"You need to include a time for the notification thats in the correct format!!!\n\n"
			"ex) t=16:00, t=5:00, t=+5\n"
		);
		return -1;
	}

	// checks if the input is in the correct format length
	// examples) t=16:00, t=5:00, t=+5
	// Note: the +n format will only be in minutes
	if(strlen(input) > 7 || strlen(input) < 4) {
		fprintf(
			stderr,
			"Incorrect time format!!!\n\n"
			"ex) t=16:00, t=5:00, t=+5\n"
		);
		return -1;
	}

	// check to make sure that the inner part of the time string has only +, :, and 0-9 numbers
	// also grabs and converts the user inputed time to int
	char userHrSubStr[3] = "";
	char userMinSubStr[5] = "";
	int userHr = -1;
	int userMins = -1;
	if(input[2] == '+') {
		// checking for t=+M style
		int j = 0;
		for(int i = 3; i < strlen(input); i++) {
			// checks if its a 0-9 number
			if(input[i] < 48 || input[i] > 57) {
				fprintf(
					stderr,
					"Incorrect time format!!!\n\n"
					"ex) t=+5\n"
				);
				return -1;
			}

			userMinSubStr[j] = input[i];
			j++;
		}

		userMins = atoi(userMinSubStr);
	} else {
		// checking for t=HH:MM or t=H:MM styles
		if(input[strlen(input) - 1] == ':') {
			fprintf(
				stderr,
				"Incorrect time format!!!\n\n"
				"ex) t=16:00, t=5:00\n"
			);
			return -1;
		}

		int j = 0;
		int HrMinFlag = 0;
		for(int i = 2; i < strlen(input); i++) {
			if(input[i] == ':' && i != 3 && i != 4) {
				fprintf(
					stderr,
					"Incorrect time format!!!\n\n"
					"ex) t=16:00, t=5:00\n"
				);
				return -1;
			}

			// checks if its not a : or a 0-9 number
			if(input[i] != ':' && (input[i] < 48 || input[i] > 57)) {
				fprintf(
					stderr,
					"Incorrect time format!!!\n\n"
					"ex) t=16:00, t=5:00\n"
				);
				return -1;
			}

			if(input[i] == ':') {
				HrMinFlag = 1;
				j = 0;
				continue;
			}

			if(HrMinFlag == 0) {
				userHrSubStr[j] = input[i];
			} else {
				userMinSubStr[j] = input[i];
			}
			j++;
		}

		// checks if there was a : in the input
		if(HrMinFlag == 0) {
			fprintf(
				stderr,
				"Incorrect time format!!!\nNote: Needs to have both Hour and Minutes\n\n"
				"ex) t=23:59, t=0:00\n"
			);
			return -1;
		}

		// checks that after the : there is two 0-9 numbers
		if(strlen(userMinSubStr) != 2) {
			fprintf(
				stderr,
				"Incorrect time format!!!\nNote: Needs to have 2 digits for the Minutes\n\n"
				"ex) t=23:59, t=0:00\n"
			);
			return -1;
		}

		userHr = atoi(userHrSubStr);
		userMins = atoi(userMinSubStr);
		if(userHr >= 24 || userHr < 0 || userMins >= 60 || userMins < 0) {
			fprintf(
				stderr,
				"Incorrect time format!!!\nNote: Needs to be in 24hr time\n\n"
				"ex) (From) t=0:00, (To) t=23:59\n"
			);
			return -1;
		}
	}

	// converts grabbed time values to a scheduled time_t value
	time_t scheduleTime = time(NULL);
	fprintf(stderr, "%ld\n", scheduleTime);	// REMOVE
	struct tm* timeInfo = localtime(&scheduleTime);
	fprintf(stderr, "before: %s\n", asctime(timeInfo));	// REMOVE
	if(userHr != -1) {
		// change to next day if input time is < current time
		if(userHr < timeInfo->tm_hour
			|| (userHr == timeInfo->tm_hour && userMins < timeInfo->tm_min))
		{
			int hrDiff = (24 - timeInfo->tm_hour) + userHr;
			scheduleTime += (((hrDiff * 60 * 60) - (timeInfo->tm_min * 60)) + (userMins * 60));
		} else {
			int hrDiff = userHr - timeInfo->tm_hour;
			int minDiff = userMins - timeInfo->tm_min;

			fprintf(stderr, "%d\n", minDiff);	// REMOVE
			scheduleTime += ((hrDiff * 60 * 60) + (minDiff * 60));
		}
	} else {
		scheduleTime += (userMins * 60);
	}
	timeInfo = localtime(&scheduleTime);			// REMOVE
	fprintf(stderr, "after: %s\n", asctime(timeInfo));	// REMOVE

	return scheduleTime;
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
