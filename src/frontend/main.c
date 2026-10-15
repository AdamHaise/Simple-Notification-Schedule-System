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
			"ex: snss 16:00 \"notification subject\" \"notification body\"\n"
			"or\n"
			"ex: snss 5:00 \"tea is done!!!\"\n"
		);
		return 1;
	}

	Message msg;
	msg.msg_type = 1;
	msg.bodyFlag = false;
	msg.time = cleanAndConvertTimeInput(argv[1]);
	cleanTextInput(argv[2], msg.msg_subject);
	if(argc == 4) {
		msg.bodyFlag = true;
		cleanTextInput(argv[3], msg.msg_body);
	}

	printf(
		"msg type = %ld\n"
		"msg bodyFlag = %d\n"
		"msg time = %ld\n"
		"msg sub = %s\n"
		"msg body = %s\n",
		msg.msg_type,
		msg.bodyFlag,
		msg.time,
		msg.msg_subject,
		msg.msg_body
	);

	return 0;
}
