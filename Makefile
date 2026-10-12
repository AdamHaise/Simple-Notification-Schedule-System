C = gcc
FLAGS = -Wall
FILES = src/main.c src/libraries/dynPrioQ.c

.PHONY: clean main

# default make command builds to release
main: cleanRelease
	mkdir -p release
	$(C) $(FLAGS) $(FILES) -o release/run
	@echo "=======================================================\n"
	@./release/run

# make debug used for testing new code
debug: cleanDebug
	mkdir -p debug
	$(C) $(FLAGS) $(FILES) -o debug/run
	@echo "=======================================================\n"
	@./debug/run

cleanRelease:
	rm -fv release/run

cleanDebug:
	rm -fv debug/run

clean:
	rm -fv release/run
	@echo
	rm -fv debug/run
