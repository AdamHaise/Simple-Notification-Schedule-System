#include <stdio.h>
#include "../libraries/dynPrioQ.h"
#include "../libraries/InputSanitizer.h"
#include "../libraries/Message.h"

int main(int argc, char** argv) {
	// checks to make sure that the right number of inputs are given
	if(argc > 4 || argc < 3) {
		fprintf(
			stderr,
			"Incorrect number of inputs!!!\n\n"
			"ex: snss t=16:00 \"notification subject\" \"notification body\"\n"
			"or\n"
			"ex: snss t=+5 \"tea is done!!!\"\n"
		);
		return 1;
	}

	// build a Message struct for sending to message queue
	Message msg;
	msg.msg_type = 1;
	msg.bodyFlag = false;

	// checks if time is good
	if((msg.time = verifiesAndConvertTimeInput(argv[1])) == -1) {
		return 1;
	}

	// checks if subject is good
	if(verifiesTextInput(argv[2], msg.msg_subject, sizeof(msg.msg_subject)) == -1) {
		return 1;
	}

	// checks if there is a body
	if(argc == 4) {
		msg.bodyFlag = true;
		// checks if body is good
		if(verifiesTextInput(argv[3], msg.msg_body, sizeof(msg.msg_body)) == -1) {
			return 1;
		}
	}

	// outputs the msg struct
	printf(
		"msg type = %ld\n"
		"msg bodyFlag = %d\n"
		"msg time = %ld\n"
		"msg sub = %s\n"
		"msg body = %s\n"
		"msg size = %zu\n",
		msg.msg_type,
		msg.bodyFlag,
		msg.time,
		msg.msg_subject,
		msg.msg_body,
		sizeof(msg)
	);

	return 0;
}
