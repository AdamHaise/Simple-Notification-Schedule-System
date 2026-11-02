#include "MessageSender.h"

// Builds the Message struct to be sent to the message queue
// returns 0 on success and -1 on failure
int messageBuilder(Message* msg, int argc, char** argv) {
	msg->msg_type = 1;
	msg->bodyFlag = false;

	// checks if time is good and converts it to time_t
	if((msg->time = verifiesAndConvertTimeInput(argv[1])) == -1) {
		return -1;
	}

	// checks if subject is good
	if(verifiesTextInput(argv[2], msg->msg_subject, sizeof(msg->msg_subject)) == -1) {
		return -1;
	}

	// checks if there is a body
	if(argc == 4) {
		msg->bodyFlag = true;
		// checks if body is good
		if(verifiesTextInput(argv[3], msg->msg_body, sizeof(msg->msg_body)) == -1) {
			return -1;
		}
	}

	return 0;
}

// Checks if the message queue already exists and makes it if needed
// returns message queue id on success and -1 on failure
int messageQueueGenerator(bool* qExists) {
	// checks if a the /tmp/ file for the message queue key exist and if not then create it
	if(access("/tmp/Simple-Notification-Schedule-System-Unique-MSGQ-File", F_OK) == -1) {
		FILE* fptr;
		// close newly created file if there wasn't an error
		if((fptr = fopen("/tmp/Simple-Notification-Schedule-System-Unique-MSGQ-File", "w")) != NULL) {
			fclose(fptr);
			fptr = NULL;
		} else {
			// there was an error opening the file
			#ifdef DEBUG
			fprintf(stderr, "Error creating /tmp/ message queue file for key!!!\n");
			#endif
			return -1;
		}
	}

	// generating the message queue key
	key_t key;
	if((key = ftok("/tmp/Simple-Notification-Schedule-System-Unique-MSGQ-File", 7777)) == -1) {
		#ifdef DEBUG
		fprintf(stderr, "ftok() failed with /tmp/ file and 7777 custom value!!!\n");
		#endif
		return -1;
	}

	// check if message queue already exists with key
	if(msgget(key, 0) == -1) {
		*qExists = false;
	}

	// creating the message queue with key
	int msqid;
	// the 0600 gives only read write permissions to owner
	if((msqid = msgget(key, 0600 | IPC_CREAT)) == -1) {
		#ifdef DEBUG
		fprintf(stderr, "failed to create message queue!!!\n");
		#endif
		return -1;
	}

	return msqid;
}

// sends the built Message struct to the message queue
// returns 0 on success and -1 on failure
int sendMessage(int msqid, Message* msg) {
	if(msgsnd(msqid, msg, sizeof(*msg), IPC_NOWAIT) == -1) {
		#ifdef DEBUG
		fprintf(stderr, "send to message queue failed!!!\n");
		#endif
		return -1;
	}

	return 0;
}

// if the backend linux daemon isn't running this starts it
// returns 0 on success and -1 on failure
int startBackend(bool qExists, int msqid) {
	if(!qExists) {
		#ifdef DEBUG
		int ret = system(DEBUG_PATH_TO_BBIN);
		#else
		int ret = system("/usr/local/bin/snssDaemonStarter/snssDaemon");
		#endif
		if(ret == -1) {
			#ifdef DEBUG
			fprintf(
				stderr,
				"failed to start backend!!!\n\n"
				"cleaning up message queue\n"
			);
			#endif

			//removing message queue
			if(msgctl(msqid, IPC_RMID, NULL) == -1) {
				#ifdef DEBUG
				fprintf(stderr, "failed to remove message queue!!!\n");
				#endif
				return -1;
			}

			return -1;
		}
	}

	return 0;
}
