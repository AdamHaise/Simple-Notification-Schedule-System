#ifndef INPUTSANITIZER_H
#define INPUTSANITIZER_H

// Standard C Libraries
#include <stdio.h>
#include <time.h>
#include <string.h>
#include <stdlib.h>
#include <stdbool.h>

// Function Declarations
time_t verifiesAndConvertTimeInput(char* input);

int verifiesTextInput(char* input, char msgTextBuffer[], size_t bufferSize);

#endif
