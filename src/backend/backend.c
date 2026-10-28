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

	// checks if a the /tmp/ file for the message queue key exist
	if(access("/tmp/Simple-Notification-Schedule-System-Unique-MSGQ-File", F_OK) == -1) {
		system(
		       "notify-send "
		       "\"Error with snss backend\" "
		       "\"the /tmp/ file for message queue doesn't exist!!!\""
		);

		// free the dynamic priority queue
		deleteQ(localMsgQ);
		localMsgQ = NULL;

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

		// free the dynamic priority queue
		deleteQ(localMsgQ);
		localMsgQ = NULL;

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

		// free the dynamic priority queue
		deleteQ(localMsgQ);
		localMsgQ = NULL;

		return 1;
	}

	// recieving messages from queue
	Message* msg = (Message*) malloc(sizeof(Message));

	if(msgrcv(msqid, msg, sizeof(*msg), 1, 0) == -1) {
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

			// free the dynamic priority queue
			deleteQ(localMsgQ);
			localMsgQ = NULL;

			return 1;
		}

		// free the dynamic priority queue
		deleteQ(localMsgQ);
		localMsgQ = NULL;

		return 1;
	}

	// enqueueing the recieved message
	enqueue(&localMsgQ, msg);
	msg = NULL;

	// dequeueing the message
	Message* currMsg = (Message*) dequeue(&localMsgQ);

	// handle current message
	char buffer[1024];
	sprintf(buffer, "notify-send \"%s\" \"%s\"", currMsg->msg_subject, currMsg->msg_body);
	system(buffer);

	// free the localMsgQ dequeued current message
	free(currMsg);
	currMsg = NULL;

	// free the dynamic priority queue
	deleteQ(localMsgQ);
	localMsgQ = NULL;

	// destory message queue
	if(msgctl(msqid, IPC_RMID, NULL) == -1) {
		system(
		       "notify-send "
		       "\"Error with snss backend\" "
		       "\"msgctl() returned with -1, failed to destroy message queue!!!\""
		);
		return 1;
	}

	// test output REMOVE LATER: start
	// char buffer[1024];
	// sprintf(buffer, "notify-send \"%s\" \"%s\"", msg.msg_subject, msg.msg_body);
	// system(buffer);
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
