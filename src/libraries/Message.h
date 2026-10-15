#ifndef MESSAGE_H
#define MESSAGE_H

#include <time.h>
#include <stdbool.h>

typedef struct {
	long msg_type;
	bool bodyFlag;
	time_t time;
	char msg_subject[504];
	char msg_body[504];
} Message;

#endif
