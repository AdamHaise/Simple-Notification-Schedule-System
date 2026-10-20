#ifndef INPUTSANITIZER_H
#define INPUTSANITIZER_H

#include <stdio.h>
#include <time.h>
#include <string.h>
#include <stdlib.h>
#include <stdbool.h>

// checks if the time input is good and converts it to type time_t
time_t verifiesAndConvertTimeInput(char* input);

// checks if the text input isn't going to break out of single quotes
int verifiesTextInput(char* input, char msgTextBuffer[], size_t bufferSize);

#endif
