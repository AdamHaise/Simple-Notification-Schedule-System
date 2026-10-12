C = gcc
FLAGS = -Wall

.PHONY: clean main

# default make command builds to release
main: cleanRelease
	$(C) $(FLAGS) src/main.c -o release/run
	@echo "=======================================================\n"
	@./release/run

# make debug used for testing new code
debug: cleanDebug
	$(C) $(FLAGS) src/main.c -o debug/run
	@echo "=======================================================\n"
	@./debug/run

cleanRelease:
	rm -fv release/run

cleanDebug:
	rm -fv debug/run
