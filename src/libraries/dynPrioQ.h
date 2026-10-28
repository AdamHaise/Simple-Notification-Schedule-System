#ifndef DYNPRIOQ_H
#define DYNPRIOQ_H

#include <stdlib.h>
#include <pthread.h>

// change the Q_TYPE macro value to the desired type for the queue
#define Q_TYPE void*

// creates and returns a default size queue.
// argument allows for a custom comparison fuction for reHeapUp and reHeapDown.
// returns NULL on error (if no custom comparison function is passed it will error).
// IMPORTANT 1: the comparison function must take in (Q_TYPE parent, Q_TYPE child)
// for the args and output either a 1 for true and 0 for false
Q_TYPE* createQ(int (*comp)(Q_TYPE, Q_TYPE)); 

// frees the queue's memory
// but up to the user to free the dynamic memory
// stored in the queue
void deleteQ(Q_TYPE* queue);

// adds item to the end of the queue.
// returns 0 on success and -1 on error.
// need to pass address of ptr to queue address because
// you may need to change the queue address if reallocarray()
// return a new address.
int enqueue(Q_TYPE** queue, Q_TYPE item);

// removes first item in queue and returns it.
// need to pass address of ptr to queue address because
// you may need to change the queue address if reallocarray()
// return a new address.
Q_TYPE dequeue(Q_TYPE** queue);

// returns a first element and because its Q_TYPE it will be an address.
// returns NULL if queue is empty.
// DANGER: if you free that returned pointer the data structure will break!!!
Q_TYPE peekQ(Q_TYPE** queue);

#endif
