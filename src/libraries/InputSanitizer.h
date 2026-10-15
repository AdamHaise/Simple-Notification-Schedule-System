#ifndef INPUTSANITIZER_H
#define INPUTSANITIZER_H

#include <time.h>
#include <string.h>

time_t cleanAndConvertTimeInput(char* input);

void cleanTextInput(char* input, char msgTextBuffer[]);

#endif
