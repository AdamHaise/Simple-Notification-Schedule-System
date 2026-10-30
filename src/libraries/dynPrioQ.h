#ifndef DYNPRIOQ_H
#define DYNPRIOQ_H

// Standard C Libraries
#include <stdlib.h>
#include <pthread.h>

// Type Macro For Queue
#define Q_TYPE void*

// Function Declarations
Q_TYPE* createQ(int (*comp)(Q_TYPE, Q_TYPE)); 

void deleteQ(Q_TYPE* queue);

void enqueue(Q_TYPE** queue, Q_TYPE item);

Q_TYPE dequeue(Q_TYPE** queue);

Q_TYPE peekQ(Q_TYPE** queue);

#endif
