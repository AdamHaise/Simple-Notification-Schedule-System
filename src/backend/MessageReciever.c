#include "MessageReciever.h"

int get_IPC_msgQID() {
	// checks if a the /tmp/ file for the message queue key exist
	if(access("/tmp/Simple-Notification-Schedule-System-Unique-MSGQ-File", F_OK) == -1) {
		system(
			"notify-send "
			"\"Error with snss backend\" "
			"\"the /tmp/ file for message queue doesn't exist!!!\""
		);

		return -1;
	}

	// generating the message queue key
	key_t key;
	if((key = ftok("/tmp/Simple-Notification-Schedule-System-Unique-MSGQ-File", 7777)) == -1) {
		system(
			"notify-send "
			"\"Error with snss backend\" "
			"\"ftok() failed with /tmp/ file and 7777 custom value!!!\""
		);

		return -1;
	}

	// getting the message queue id
	int IPC_msgQID;
	if((IPC_msgQID = msgget(key, 0)) == -1) {
		system(
			"notify-send "
			"\"Error with snss backend\" "
			"\"msgget() returned with -1, no message queue exists!!!\""
		);

		return -1;
	}

	return IPC_msgQID;
}

void* recieveMessage(void* info) {
	int msqid = ((Info_For_Queues*) info)->IPC_msgQID;
	Q_TYPE* localMsgQ = ((Info_For_Queues*) info)->localQ;

	// recieving messages from queue
	Message* msg = (Message*) malloc(sizeof(Message));

	while(msgrcv(msqid, msg, sizeof(*msg), 1, 0) != -1) {
		// enqueueing the recieved message
		enqueue(&localMsgQ, msg);
		msg = NULL;
	}

	// error on message message recieve
	system(
		"notify-send "
		"\"Error with snss backend\" "
		"\"msgrcv() returned with -1, failed to recieve message from queue!!!\""
	);

	return NULL;
}
