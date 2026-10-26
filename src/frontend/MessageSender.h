#ifndef MESSAGESENDER_H
#define MESSAGESENDER_H

// Standard C Libraries
#include <stdio.h>
#include <unistd.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <stdlib.h>

// Custom C Libraries
#include "../libraries/InputSanitizer.h"
#include "../libraries/Message.h"

// Function Declarations
int messageBuilder(Message* msg, int argc, char** argv);

int messageQueueGenerator(bool* qExists);

int sendMessage(int msqid, Message* msg);

int startBackend(bool qExists, int msqid);

#endif
