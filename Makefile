C = gcc
FLAGS = -Wall -lpthread
FILES = src/main.c src/libraries/dynPrioQ.c

.PHONY: clean main

# default make command builds to release
main: cleanRelease
	mkdir -p release
	$(C) $(FLAGS) $(FILES) -o release/run
	@echo "=======================================================\n"
	@echo "Finished Building Release!!!"

# make release build and runs it: used for compiling and running release build
releaseBuildAndRun: cleanRelease
	mkdir -p release
	$(C) $(FLAGS) $(FILES) -o release/run
	@echo "=======================================================\n"
	@./release/run

# make debug build: used for just compiling new code
debug: cleanDebug
	mkdir -p debug
	$(C) $(FLAGS) $(FILES) -o debug/run
	@echo "=======================================================\n"
	@echo "Finished Building Debug!!!"

# make debug build and runs it: used for compiling and testing new code
debugBuildAndRun: cleanDebug
	mkdir -p debug
	$(C) $(FLAGS) $(FILES) -o debug/run
	@echo "=======================================================\n"
	@./debug/run

# just cleans release build directory
cleanRelease:
	rm -fv release/run

# just cleans debug build directory
cleanDebug:
	rm -fv debug/run

# cleans all output directories
clean:
	rm -fv release/run
	@echo
	rm -fv debug/run
