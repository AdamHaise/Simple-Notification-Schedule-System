#include <stdio.h>
#include <unistd.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <stdlib.h>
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

	// checks if time is good and converts it to time_t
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

	// checks if a the /tmp/ file for the message queue key exist and if not then create it
	if(access("/tmp/Simple-Notification-Schedule-System-Unique-MSGQ-File", F_OK) == -1) {
		FILE* fptr;
		// close newly created file if there wasn't an error
		if((fptr = fopen("/tmp/Simple-Notification-Schedule-System-Unique-MSGQ-File", "w")) != NULL) {
			fclose(fptr);
			fptr = NULL;
		} else {
			// there was an error opening the file
			fprintf(stderr, "Error creating /tmp/ message queue file for key!!!\n");
			return 1;
		}
	}

	// generating the message queue key
	key_t key;
	if((key = ftok("/tmp/Simple-Notification-Schedule-System-Unique-MSGQ-File", 7777)) == -1) {
		fprintf(stderr, "ftok() failed with /tmp/ file and 7777 custom value!!!\n");
		return 1;
	}

	// check if message queue already exists with key
	bool qExists = true;
	if(msgget(key, 0006) == -1) {
		qExists = false;
	}


	// creating the message queue with key
	int msqid;
	// the 0600 gives only read write permissions to owner
	if((msqid = msgget(key, 0600 | IPC_CREAT)) == -1) {
		fprintf(stderr, "failed to create message queue!!!\n");
		return 1;
	}

	// send message to the queue
	if(msgsnd(msqid, &msg, sizeof(msg), IPC_NOWAIT) == -1) {
		fprintf(stderr, "send to message queue failed!!!\n");
		return 1;
	}

	// if queue isn't up that means backend isn't running so start it
	if(!qExists) {
		system("/usr/local/bin/snssDaemonStarter/snssDaemon");
	}

	// success output
	printf(
	       "Successfully scheduled the notification!!!\n\n"
	       "Time: %s\n"
	       "Subject: %s\n"
	       "Body: %s\n",
	       argv[1],
	       msg.msg_subject,
	       msg.msg_body
	);

	return 0;
}
