#ifndef MESSAGERECIEVER_H
#define MESSAGERECIEVER_H

// Standard C Libraries
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <time.h>
#include <stdbool.h>

// Custom C Libraries
#include "../libraries/Message.h"
#include "../libraries/dynPrioQ.h"

// struct for passing both queues info to the message reciever thread
typedef struct {
	int IPC_msgQID;
	Q_TYPE* localQ;
	pthread_mutex_t* LocalQ_Time_LOCK;
	pthread_cond_t* LocalQ_Time_COND;
	volatile bool* SIGNAL_FLAG;
} Info_For_Queues;

// Function Declarations
int get_IPC_msgQID();

void* recieveMessage(void* info);

#endif
