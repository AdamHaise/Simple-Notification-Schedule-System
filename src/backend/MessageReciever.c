#include "MessageReciever.h"

// returns the IPC message queue id value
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

// the function that the recieve message thread runs
void* recieveMessage(void* info) {
	// copying the sent over info
	int msqid = ((Info_For_Queues*) info)->IPC_msgQID;
	Q_TYPE* localMsgQ = ((Info_For_Queues*) info)->localQ;
	pthread_mutex_t* LocalQ_Time_LOCK = ((Info_For_Queues*) info)->LocalQ_Time_LOCK;
	pthread_cond_t* LocalQ_Time_COND = ((Info_For_Queues*) info)->LocalQ_Time_COND;
	volatile bool* SIGNAL_FLAG = ((Info_For_Queues*) info)->SIGNAL_FLAG;

	// recieving messages from IPC messsage queue
	Message* msg = (Message*) malloc(sizeof(Message));
	pthread_mutex_lock(LocalQ_Time_LOCK);
	while(msgrcv(msqid, msg, sizeof(*msg), 1, 0) != -1) {
		// moves recieved message to the local dynamic priority queue
		enqueue(&localMsgQ, msg);
		msg = NULL;

		// wakes up main thread for execution alignment
		if(*SIGNAL_FLAG) {
			*SIGNAL_FLAG = false;
			pthread_cond_signal(LocalQ_Time_COND);
			pthread_mutex_unlock(LocalQ_Time_LOCK);
		}
	}

	// error on message recieve
	system(
		"notify-send "
		"\"Error with snss backend\" "
		"\"msgrcv() returned with -1, failed to recieve message from queue!!!\""
	);

	return NULL;
}
