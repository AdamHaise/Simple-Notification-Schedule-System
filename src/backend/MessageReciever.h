#ifndef MESSAGERECIEVER_H
#define MESSAGERECIEVER_H

// Standard C Libraries
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <time.h>

// Custom C Libraries
#include "../libraries/Message.h"
#include "../libraries/dynPrioQ.h"

typedef struct {
	int IPC_msgQID;
	Q_TYPE* localQ;
} Info_For_Queues;

// Function Declarations
int get_IPC_msgQID();

void* recieveMessage(void* info);

#endif
