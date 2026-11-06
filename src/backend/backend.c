#include "MessageReciever.h"

// comparison logic to for local dynamic prio queue
int customCompare(Q_TYPE x, Q_TYPE y) {
	return (*((Message*) x)).time > (*((Message*) y)).time;
}

int main() {
	// spawns the backend daemon
	int pid;
	if((pid = daemon(0, 0)) == -1) {
		#ifdef DEBUG
		system(
		       "notify-send "
		       "\"Error with snss backend\" "
		       "\"the daemon failed to start!!!\""
		);
		#endif
		return 1;
	}

	// create local dynamic priority queue
	Q_TYPE* localMsgQ = createQ(customCompare);
	if(localMsgQ == NULL) {
		#ifdef DEBUG
		system(
		       "notify-send "
		       "\"Error with snss backend\" "
		       "\"the dynamic priority queue wasn't created!!!\""
		);
		#endif
		return 1;
	}

	// get IPC message queue info
	int IPC_msgQID; 
	if((IPC_msgQID = get_IPC_msgQID()) == -1) {
		deleteQ(localMsgQ);
		localMsgQ = NULL;
		return 1;
	}

	// thread locking and conditional variables
	pthread_mutex_t LocalQ_Time_LOCK;
	pthread_cond_t LocalQ_Time_COND;
	volatile bool SIGNAL_FLAG = true;

	pthread_mutex_init(&LocalQ_Time_LOCK, NULL);
	pthread_cond_init(&LocalQ_Time_COND, NULL);

	// bundling data structure info into struct for passing to recieve message thread
	Info_For_Queues infoForQs = { 
		IPC_msgQID,
		localMsgQ,
		&LocalQ_Time_LOCK,
		&LocalQ_Time_COND,
		&SIGNAL_FLAG
	};

	// starting recieve message thread and handling alignment of threads
	pthread_mutex_lock(&LocalQ_Time_LOCK);

	pthread_t msgReciever;
	pthread_create(&msgReciever, NULL, recieveMessage, &infoForQs);

	while(SIGNAL_FLAG) {
		pthread_cond_wait(&LocalQ_Time_COND, &LocalQ_Time_LOCK);
	}

	pthread_mutex_unlock(&LocalQ_Time_LOCK);

	pthread_mutex_destroy(&LocalQ_Time_LOCK);
	pthread_cond_destroy(&LocalQ_Time_COND);

	// handling notifications in local dynamic priority queue
	Message* peekedMsg;
	while((peekedMsg = (Message*) peekQ(&localMsgQ)) != NULL) {
		if(peekedMsg->time > time(NULL)) {
			peekedMsg = NULL;
			sleep(1);
			continue;
		}

		Message* currMsg = (Message*) dequeue(&localMsgQ);

		if(currMsg->bodyFlag == false) {
			char buffer[524];
			sprintf(buffer, "notify-send \"%s\"", currMsg->msg_subject);
			if(system(buffer) == -1) {
				#ifdef DEBUG
				system(
					"notify-send "
					"\"Error with snss backend\" "
					"\"Failed to output message that was dequeued from local priority queue for system() call!!!\""
				);
				#endif
			}
		} else {
			char buffer[1024];
			sprintf(buffer, "notify-send \"%s\" \"%s\"", currMsg->msg_subject, currMsg->msg_body);
			if(system(buffer) == -1) {
				#ifdef DEBUG
				system(
					"notify-send "
					"\"Error with snss backend\" "
					"\"Failed to output message that was dequeued from local priority queue for system() call!!!\""
				);
				#endif
			}
		}

		free(currMsg);
		currMsg = NULL;
	}

	// cancel recieve message thread
	pthread_cancel(msgReciever);
	pthread_join(msgReciever, NULL);

	// free the local dynamic priority queue
	deleteQ(localMsgQ);
	localMsgQ = NULL;

	// destory IPC message queue
	if(msgctl(IPC_msgQID, IPC_RMID, NULL) == -1) {
		#ifdef DEBUG
		system(
		       "notify-send "
		       "\"Error with snss backend\" "
		       "\"msgctl() returned with -1, failed to destroy message queue!!!\""
		);
		#endif
		return 1;
	}

	return 0;
}
