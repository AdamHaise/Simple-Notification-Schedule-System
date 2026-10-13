#include "dynPrioQ.h"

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

void deleteQ(Q_TYPE* queue) {
	free(queue);
	pthread_mutex_destroy(&LOCK);
}

// might need to remove function because hard to lock the shared data with multiple threads
// given that this function will most likely be called for looping through the queue.
// can instead add a functions that makes and returns a current copy of queue which would allow
// for locking the queue at time of copy.
int getQ_IDX() {
	return Q_IDX;
}

static void swapQ_TYPE(Q_TYPE* x, Q_TYPE* y) {
	Q_TYPE temp = *x;
	*x = *y;
	*y = temp;
}

int enqueue(Q_TYPE** queue, Q_TYPE item) {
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

	return 0;
}

static void expandQ(Q_TYPE** queue) {
	Q_TYPE* temp = (Q_TYPE*) reallocarray(*queue, CURRENT_SIZE += DEFAULT_SIZE, sizeof(Q_TYPE));
	if(temp != NULL) {
		*queue = temp;
		temp = NULL;
	}
}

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

Q_TYPE dequeue(Q_TYPE** queue) {
	// locking with mutex for shared data safety
	pthread_mutex_lock(&LOCK);

	Q_TYPE deQ_value = (*queue)[0];

	// if Q_IDX - 1 would be == 0
	// then set the index to 0 and set empty flag to true
	// and return the last element in the queue
	if(Q_IDX - 1 == 0) {
		// unlocks the mutex
		pthread_mutex_unlock(&LOCK);
		Q_IDX = 0;
		EMPTY = 1;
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

static void shrinkQ(Q_TYPE** queue) {
	Q_TYPE* temp = (Q_TYPE*) reallocarray(*queue, CURRENT_SIZE -= DEFAULT_SIZE, sizeof(Q_TYPE));
	if(temp != NULL) {
		*queue = temp;
		temp = NULL;
	}
}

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
