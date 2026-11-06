#include "MessageSender.h"

int main(int argc, char** argv) {
	// checks to make sure that the right number of inputs are given
	if(argc > 4 || argc < 3) {
		fprintf(
			stderr,
			"Incorrect number of inputs!!!\n\n"
			"ex: snss t=16:00 \'notification subject\' \'notification body\'\n"
			"or\n"
			"ex: snss t=+5 \'tea is done!!!\'\n"
		);
		return 1;
	}

	// build a Message struct for sending to message queue
	Message msg;
	if(messageBuilder(&msg, argc, argv) == -1) { return 1; }

	// generates message queue if needed
	int msqid;
	bool qExists = true;
	if((msqid = messageQueueGenerator(&qExists)) == -1) { return 1; }

	// send message to the queue
	if(sendMessage(msqid, &msg) == -1) { return 1; }

	// starts the backend if needed
	if(startBackend(qExists, msqid) == -1) { return 1; }

	// success output
	if(msg.bodyFlag == false) {
		printf(
			"Successfully scheduled the notification!!!\n\n"
			"Time: %s\n"
			"Subject: %s\n",
			argv[1],
			msg.msg_subject
		);
	} else {
		printf(
			"Successfully scheduled the notification!!!\n\n"
			"Time: %s\n"
			"Subject: %s\n"
			"Body: %s\n",
			argv[1],
			msg.msg_subject,
			msg.msg_body
		);
	}

	return 0;
}
