#include "MessageReciever.h"

// returns the IPC message queue id value
int get_IPC_msgQID() {
	// checks if a the /tmp/ file for the message queue key exist
	if(access("/tmp/Simple-Notification-Schedule-System-Unique-MSGQ-File", F_OK) == -1) {
		#ifdef DEBUG
		system(
			"notify-send "
			"\"Error with snss backend\" "
			"\"the /tmp/ file for message queue doesn't exist!!!\""
		);
		#endif
		return -1;
	}

	// generating the message queue key
	key_t key;
	if((key = ftok("/tmp/Simple-Notification-Schedule-System-Unique-MSGQ-File", 7777)) == -1) {
		#ifdef DEBUG
		system(
			"notify-send "
			"\"Error with snss backend\" "
			"\"ftok() failed with /tmp/ file and 7777 custom value!!!\""
		);
		#endif
		return -1;
	}

	// getting the message queue id
	int IPC_msgQID;
	if((IPC_msgQID = msgget(key, 0)) == -1) {
		#ifdef DEBUG
		system(
			"notify-send "
			"\"Error with snss backend\" "
			"\"msgget() returned with -1, no message queue exists!!!\""
		);
		#endif
		return -1;
	}

	return IPC_msgQID;
}

// the clean up function for the recieve message thread
void thread_cancelation_handler(void* arg) {
	// copying nessesary variables from passed struct
	int msqid = ((Info_For_Queues*) arg)->IPC_msgQID;
	Q_TYPE* localMsgQ = ((Info_For_Queues*) arg)->localQ;

	// checking if the local dynamic priority queue isn't emtpy
	if(peekQ(&localMsgQ) != NULL) {
		#ifdef DEBUG
		system(
			"notify-send "
			"\"Error with snss backend\" "
			"\"exiting with messages in local dynamic priority queue!!!\""
		);
		#endif
	}

	// checking if the IPC message queue isn't empty
	struct msqid_ds msqInfo;
	if(msgctl(msqid, IPC_STAT, &msqInfo) == -1) {
		#ifdef DEBUG
		system(
			"notify-send "
			"\"Error with snss backend\" "
			"\"failed to check status of IPC message queue on exit!!!\""
		);
		#endif
	} else if(msqInfo.msg_qnum > 0) {
		#ifdef DEBUG
		system(
			"notify-send "
			"\"Error with snss backend\" "
			"\"exiting with messages in IPC message queue!!!\""
		);
		#endif
	}
}

// the function that the recieve message thread runs
void* recieveMessage(void* info) {
	// copying the sent over info
	int msqid = ((Info_For_Queues*) info)->IPC_msgQID;
	Q_TYPE* localMsgQ = ((Info_For_Queues*) info)->localQ;
	pthread_mutex_t* LocalQ_Time_LOCK = ((Info_For_Queues*) info)->LocalQ_Time_LOCK;
	pthread_cond_t* LocalQ_Time_COND = ((Info_For_Queues*) info)->LocalQ_Time_COND;
	volatile bool* SIGNAL_FLAG = ((Info_For_Queues*) info)->SIGNAL_FLAG;

	// setting a clean up function for handling cancelation request while blocking on msgrcv()
	pthread_cleanup_push(thread_cancelation_handler, info);

	// recieving messages from IPC messsage queue
	Message* msg = (Message*) malloc(sizeof(Message));
	pthread_mutex_lock(LocalQ_Time_LOCK);
	while(msgrcv(msqid, msg, sizeof(*msg), 1, 0) != -1) {
		// moves recieved message to the local dynamic priority queue
		enqueue(&localMsgQ, msg);
		msg = (Message*) malloc(sizeof(Message));

		// wakes up main thread for execution alignment
		if(*SIGNAL_FLAG) {
			*SIGNAL_FLAG = false;
			pthread_cond_signal(LocalQ_Time_COND);
			pthread_mutex_unlock(LocalQ_Time_LOCK);
		}
	}

	// error on message recieve
	#ifdef DEBUG
	system(
		"notify-send "
		"\"Error with snss backend\" "
		"\"msgrcv() returned with -1, failed to recieve message from queue!!!\""
	);
	#endif

	// if msgrcv() returns -1 then current msg wasn't enqueued and must be freed
	free(msg);
	msg = NULL;

	// skips executing thread clean up function
	pthread_cleanup_pop(0);

	return NULL;
}
