#ifndef DYNPRIOQ_H
#define DYNPRIOQ_H

#include <stdlib.h>
#include <pthread.h>

// change the Q_TYPE macro value to the desired type for the queue
#define Q_TYPE void*
#define DEFAULT_SIZE 10 // starting size of the queue

// using static at file scope because it
// limits this global variable's visiability
// to just this single c file
// prevents gcc linker error
static int Q_IDX = 0; // basicly the current number of elements in the queue
static int CURRENT_SIZE = DEFAULT_SIZE;
static int EMPTY = 1;
static int (*Comp_Q_TYPE)(Q_TYPE, Q_TYPE) = NULL;
static pthread_mutex_t LOCK;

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

// returns the queue index value,
// NOTE: the returned index value == the number of elements in queue
// IMPORTANT: to look at the last element in queue do queue[getQ_IDX() - 1]
int getQ_IDX();

// used to swap the values around in the queue.
// ment to be used in reHeapUp and reHeapDown.
static void swapQ_TYPE(Q_TYPE* x, Q_TYPE* y);

// adds item to the end of the queue.
// returns 0 on success and -1 on error.
// need to pass address of ptr to queue address because
// you may need to change the queue address if reallocarray()
// return a new address.
int enqueue(Q_TYPE** queue, Q_TYPE item);

// just increases the size of the queue by DEFAULT_SIZE amount.
// also its static because it should only
// be accessed by functions in this file.
static void expandQ(Q_TYPE** queue);

// used by enqueue to heapify the queue after adding a new element.
static void reHeapUp(Q_TYPE** queue);

// removes first item in queue and returns it.
// need to pass address of ptr to queue address because
// you may need to change the queue address if reallocarray()
// return a new address.
Q_TYPE dequeue(Q_TYPE** queue);

// just decreases the size of the queue by DEFAULT_SIZE amount.
// also its static because it should only
// be accessed by functions in this file.
static void shrinkQ(Q_TYPE** queue);

// used by dequeue to heapify the queue when trying to remove the first element
static void reHeapDown(Q_TYPE** queue);

#endif
