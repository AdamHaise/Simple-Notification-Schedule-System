#ifndef MESSAGE_H
#define MESSAGE_H

// Standard C Libraries
#include <time.h>
#include <stdbool.h>

// Message Struct
typedef struct {
	long msg_type;
	bool bodyFlag;
	time_t time;
	char msg_subject[500];
	char msg_body[500];
} Message;

#endif
