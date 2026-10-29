#include "MessageReciever.h"

// comparison logic to for prio queue
int customCompare(Q_TYPE x, Q_TYPE y) {
	return (*((Message*) x)).time > (*((Message*) y)).time;
}

int main() {
	// spawns the linux daemon which forks and exits the parent process
	int pid;
	if((pid = daemon(0, 0)) == -1) {
		system(
		       "notify-send "
		       "\"Error with snss backend\" "
		       "\"the daemon failed to start!!!\""
		);
		return 1;
	}

	// create dynamic priority queue
	Q_TYPE* localMsgQ = createQ(customCompare);
	if(localMsgQ == NULL) {
		system(
		       "notify-send "
		       "\"Error with snss backend\" "
		       "\"the dynamic priority queue wasn't created!!!\""
		);
		return 1;
	}

	// get IPC message queue info
	int IPC_msgQID; 
	if((IPC_msgQID = get_IPC_msgQID()) == -1) {
		// free the dynamic priority queue
		deleteQ(localMsgQ);
		localMsgQ = NULL;

		return 1;
	}

	// thread locking variables
	pthread_mutex_t LocalQ_Time_LOCK;
	pthread_cond_t LocalQ_Time_COND;
	volatile bool SIGNAL_FLAG = true;

	// making the info for queues struct to pass to recieve message thread
	Info_For_Queues infoForQs = { 
		IPC_msgQID,
		localMsgQ,
		&LocalQ_Time_LOCK,
		&LocalQ_Time_COND,
		&SIGNAL_FLAG
	};

	// main thread is holding mutex lock
	pthread_mutex_init(&LocalQ_Time_LOCK, NULL);
	pthread_cond_init(&LocalQ_Time_COND, NULL);

	pthread_mutex_lock(&LocalQ_Time_LOCK);

	// start message reciever thread
	pthread_t msgReciever;
	pthread_create(&msgReciever, NULL, recieveMessage, &infoForQs);

	// main thread is waiting for recieve message thread to send conditional signal
	while(SIGNAL_FLAG) {
		pthread_cond_wait(&LocalQ_Time_COND, &LocalQ_Time_LOCK);
	}

	// main unlocks mutex lock
	pthread_mutex_unlock(&LocalQ_Time_LOCK);

	pthread_mutex_destroy(&LocalQ_Time_LOCK);
	pthread_cond_destroy(&LocalQ_Time_COND);

	Message* peekedMsg;
	while((peekedMsg = (Message*) peekQ(&localMsgQ)) != NULL) {
		// check if its time to handle the first message in the local queue
		if(peekedMsg->time > time(NULL)) {
			peekedMsg = NULL;
			sleep(1);
			continue;
		}

		// dequeueing the message
		Message* currMsg = (Message*) dequeue(&localMsgQ);

		// handle current message
		char buffer[1024];
		sprintf(buffer, "notify-send \"%s\" \"%s\"", currMsg->msg_subject, currMsg->msg_body);
		system(buffer);

		// free the localMsgQ dequeued current message
		free(currMsg);
		currMsg = NULL;
	}

	// cancel reciever thread
	pthread_cancel(msgReciever);
	pthread_join(msgReciever, NULL);

	// free the dynamic priority queue
	deleteQ(localMsgQ);
	localMsgQ = NULL;

	// destory message queue
	if(msgctl(IPC_msgQID, IPC_RMID, NULL) == -1) {
		system(
		       "notify-send "
		       "\"Error with snss backend\" "
		       "\"msgctl() returned with -1, failed to destroy message queue!!!\""
		);
		return 1;
	}

	return 0;
}
