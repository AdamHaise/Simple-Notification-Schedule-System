#include "dynPrioQ.h"

// starting size of the queue
#define DEFAULT_SIZE 10

static int Q_IDX = 0; // equal to the current number of elements
static int CURRENT_SIZE = DEFAULT_SIZE; // current total array size for queue
static int EMPTY = 1;
static int (*Comp_Q_TYPE)(Q_TYPE, Q_TYPE) = NULL; // comparison function pointer
static pthread_mutex_t LOCK;

/* 
 * Explanation: creates and returns a default sized queue
 *
 * Argument: custom comparison fuction for reHeapUp and reHeapDown
 *
 * Return:
 * 	Success --> queue pointer
 * 	Error	--> NULL
 *
 * IMPORTANT: the comparison function must take in (Q_TYPE parent, Q_TYPE child)
 * for the args and returns either a 1 for if parent > child or 0 for parent <= child
 */
Q_TYPE* createQ(int (*comp)(Q_TYPE, Q_TYPE)) {
	// checks for if the custom comparison function is NULL
	// if NULL then error
	if(comp == NULL) {
		return NULL;
	}

	Comp_Q_TYPE = comp;
	pthread_mutex_init(&LOCK, NULL);
	return (Q_TYPE*) malloc(sizeof(Q_TYPE) * DEFAULT_SIZE);
}

/* 
 * Explanation: cleans and frees the queue's memory
 *
 * Argument: the queue pointer
 *
 * Return:
 * 	No return
 */
void deleteQ(Q_TYPE* queue) {
	if(!EMPTY) {
		for(int i = 0; i < Q_IDX; i++) {
			free(queue[i]);
			queue[i] = NULL;
		}
	}
	free(queue);
	queue = NULL;
	pthread_mutex_destroy(&LOCK);
}

/* 
 * Explanation: used to swap the values around in the queue
 *
 * Arguments:
 * 	1: pointer to first element
 * 	2: pointer to second element
 *
 * Return:
 * 	No return
 */
static void swapQ_TYPE(Q_TYPE* x, Q_TYPE* y) {
	Q_TYPE temp = *x;
	*x = *y;
	*y = temp;
}

/* 
 * Explanation: increases the total size of the array for the queue by DEFAULT_SIZE amount
 *
 * Argument: pointer to the queue pointer
 *
 * Return:
 * 	No return
 */
static void expandQ(Q_TYPE** queue) {
	Q_TYPE* temp = (Q_TYPE*) reallocarray(*queue, CURRENT_SIZE += DEFAULT_SIZE, sizeof(Q_TYPE));
	if(temp != NULL) {
		*queue = temp;
		temp = NULL;
	}
}

/* 
 * Explanation: used by enqueue to fix minHeap structure after adding a new element
 *
 * Argument: pointer to the queue pointer
 *
 * Return:
 * 	No return
 */
static void reHeapUp(Q_TYPE** queue) {
	// for custom comparison logic:
	for(int temp_idx = Q_IDX;
			temp_idx > 0 &&
			Comp_Q_TYPE((*queue)[(temp_idx - 1) / 2], (*queue)[temp_idx]);
			temp_idx = (temp_idx - 1) / 2)
	{
		swapQ_TYPE(&(*queue)[(temp_idx - 1) / 2], &(*queue)[temp_idx]);
	}
}

/* 
 * Explanation: adds a new item to the queue
 *
 * Argument:
 * 	1: pointer to the queue pointer
 * 	2: element to be added
 *
 * Return:
 * 	No return
 */
void enqueue(Q_TYPE** queue, Q_TYPE item) {
	// locking with mutex for shared data safety
	pthread_mutex_lock(&LOCK);

	// checks if there is room in the queue
	if(Q_IDX > CURRENT_SIZE - 1) {
		expandQ(queue);
	}

	// inserts item at current index, reHeapUp to keep structure and increments index
	(*queue)[Q_IDX] = item;
	reHeapUp(queue);
	Q_IDX++;

	// checks if the empty flag is true
	// and sets it to false
	if(EMPTY) {
		EMPTY = 0;
	}

	// unlocks the mutex
	pthread_mutex_unlock(&LOCK);
}

/* 
 * Explanation: decreases the total size of the array for the queue by DEFAULT_SIZE amount
 *
 * Argument: pointer to the queue pointer
 *
 * Return:
 * 	No return
 */
static void shrinkQ(Q_TYPE** queue) {
	Q_TYPE* temp = (Q_TYPE*) reallocarray(*queue, CURRENT_SIZE -= DEFAULT_SIZE, sizeof(Q_TYPE));
	if(temp != NULL) {
		*queue = temp;
		temp = NULL;
	}
}

/* 
 * Explanation: used by dequeue to fix minHeap structure after removing an element
 *
 * Argument: pointer to the queue pointer
 *
 * Return:
 * 	No return
 */
static void reHeapDown(Q_TYPE** queue) {
	// for custom comparison logic:
	int temp_idx = 0;
	while(temp_idx < Q_IDX) {
		// get leftC's and rightC's index
		int leftC = (2 * temp_idx) + 1;
		int rightC = (2 * temp_idx) + 2;
		int lesserC;

		// bounds check the indexes and get the lesserC index
		if(leftC >= Q_IDX) {
			break;
		} else if(rightC >= Q_IDX) {
			lesserC = leftC;
		} else {
			lesserC = Comp_Q_TYPE((*queue)[rightC], (*queue)[leftC])
				? leftC : rightC;
		}

		// swap with lesserC value if its value is smaller than current value
		if(Comp_Q_TYPE((*queue)[temp_idx], (*queue)[lesserC])) {
			swapQ_TYPE(&(*queue)[temp_idx], &(*queue)[lesserC]);
		} else {
			break;
		}

		// update current index to lesserC
		temp_idx = lesserC;
	}
}

/* 
 * Explanation: removes first item in queue and returns it
 *
 * Argument: pointer to the queue pointer
 *
 * Return:
 * 	Success --> item in the front of queue
 * 	Error	--> NULL
 */
Q_TYPE dequeue(Q_TYPE** queue) {
	// locking with mutex for shared data safety
	pthread_mutex_lock(&LOCK);

	Q_TYPE deQ_value = (*queue)[0];

	// if Q_IDX - 1 would be == 0
	// then set the index to 0 and set empty flag to true
	// and return the last element in the queue
	if(Q_IDX - 1 == 0) {
		Q_IDX = 0;
		EMPTY = 1;
		// unlocks the mutex
		pthread_mutex_unlock(&LOCK);
		return deQ_value;
	}

	// checks if empty and returns NULL if it is
	if(EMPTY) {
		// unlocks the mutex
		pthread_mutex_unlock(&LOCK);
		return NULL;
	}

	// swapping the dequeueing element with the last element in the queue
	swapQ_TYPE(&(*queue)[0], &(*queue)[Q_IDX - 1]);

	// decrement the queue's index
	Q_IDX--;

	// calling reHeapDown to fix the min heap structure
	reHeapDown(queue);
	
	// checks if the allocated queue memory can be shrinked
	if(Q_IDX <= (CURRENT_SIZE - DEFAULT_SIZE) && CURRENT_SIZE > DEFAULT_SIZE) {
		shrinkQ(queue);
	}

	// unlocks the mutex
	pthread_mutex_unlock(&LOCK);

	return deQ_value;
}

/* 
 * Explanation: returns a copy of the first item in queue
 *
 * Argument: pointer to the queue pointer
 *
 * Return:
 * 	Success --> copy of item in the front of queue
 * 	Error	--> NULL
 *
 * DANGER: if the item is a pointer don't free it because that could break the data structure
 */
Q_TYPE peekQ(Q_TYPE** queue) {
	// locking with mutex for shared data safety
	pthread_mutex_lock(&LOCK);

	// checks if empty and returns NULL if it is
	if(EMPTY) {
		// unlocks the mutex
		pthread_mutex_unlock(&LOCK);
		return NULL;
	}

	Q_TYPE item = (*queue)[0];

	// unlocks the mutex
	pthread_mutex_unlock(&LOCK);
	return item;
}
