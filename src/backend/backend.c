#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include "../libraries/Message.h"

int main() {
	// checks if a the /tmp/ file for the message queue key exist
	if(access("/tmp/Simple-Notification-Schedule-System-Unique-MSGQ-File", F_OK) == -1) {
		system(
		       "notify-send "
		       "\"Error with snss backend\" "
		       "\"the /tmp/ file for message queue doesn't exist!!!\""
		);
		return 1;
	}

	// generating the message queue key
	key_t key;
	if((key = ftok("/tmp/Simple-Notification-Schedule-System-Unique-MSGQ-File", 7777)) == -1) {
		system(
		       "notify-send "
		       "\"Error with snss backend\" "
		       "\"ftok() failed with /tmp/ file and 7777 custom value!!!\""
		);
		return 1;
	}

	// getting the message queue id
	int msqid;
	if((msqid = msgget(key, 0)) == -1) {
		system(
		       "notify-send "
		       "\"Error with snss backend\" "
		       "\"msgget() returned with -1, no message queue exists!!!\""
		);
		return 1;
	}

	// recieving messages from queue
	Message msg;

	if(msgrcv(msqid, &msg, sizeof(msg), 1, 0) == -1) {
		system(
		       "notify-send "
		       "\"Error with snss backend\" "
		       "\"msgrcv() returned with -1, failed to recieve message from queue!!!\""
		);

		// failed to get a message so remove message queue
		if(msgctl(msqid, IPC_RMID, NULL) == -1) {
			system(
			       "notify-send "
			       "\"Error with snss backend\" "
			       "\"msgctl() returned with -1, failed to destroy message queue!!!\""
			);
			return 1;
		}
		return 1;
	}

	//destory message queue
	if(msgctl(msqid, IPC_RMID, NULL) == -1) {
		system(
		       "notify-send "
		       "\"Error with snss backend\" "
		       "\"msgctl() returned with -1, failed to destroy message queue!!!\""
		);
		return 1;
	}

	// test output REMOVE LATER: start
	// printf(
	//        "Message that was recieved!!!\n\n"
	//        "Time: %ld\n"
	//        "Subject: %s\n"
	//        "Body: %s\n",
	//        msg.time,
	//        msg.msg_subject,
	//        msg.msg_body
	// );
	// test output REMOVE LATER: end

	return 0;
}
