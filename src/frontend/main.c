#include <stdio.h>
#include "../libraries/dynPrioQ.h"

int main(int argc, char** argv) {
	// checks to make sure that the right number of inputs are given
	if(argc != 4) {
		fprintf(
			stderr,
			"Incorrect number of inputs!!!\n\n"
			"ex: <binary> 16:00 \"notification subject\" \"notification body\"\n"
		);
		return 1;
	}
	return 0;
}
