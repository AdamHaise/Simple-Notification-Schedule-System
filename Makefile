# comipler variables
C = gcc
# frontend flags
FFLAGS = -Wall
# backend flags
BFLAGS = -Wall -lpthread
# frontend files
FFILES = src/frontend/main.c src/libraries/dynPrioQ.c
# backend files
BFILES = <REPLACE LATER>
# frontend binary name
FBIN = snss
# backend binary name
BBIN = snssDaemonStarter

.PHONY: clean main

# default make command builds to release
main: cleanRelease
	mkdir -p release
	$(C) $(FFLAGS) $(FFILES) -o release/$(FBIN)
	# $(C) $(BFLAGS) $(BFILES) -o release/$(BBIN)
	@echo "=======================================================\n"
	@echo "Finished Building Release!!!"

# make release build and runs it: used for compiling and running release build
releaseBuildAndRun: cleanRelease
	mkdir -p release
	$(C) $(FFLAGS) $(FFILES) -o release/$(FBIN)
	# $(C) $(BFLAGS) $(BFILES) -o release/$(BBIN)
	@echo "=======================================================\n"
	@./release/$(FBIN)

# make debug build: used for just compiling new code
debug: cleanDebug
	mkdir -p debug
	$(C) $(FFLAGS) $(FFILES) -o debug/$(FBIN)
	# $(C) $(BFLAGS) $(BFILES) -o release/$(BBIN)
	@echo "=======================================================\n"
	@echo "Finished Building Debug!!!"

# make debug build and runs it: used for compiling and testing new code
debugBuildAndRun: cleanDebug
	mkdir -p debug
	$(C) $(FFLAGS) $(FFILES) -o debug/$(FBIN)
	# $(C) $(BFLAGS) $(BFILES) -o release/$(BBIN)
	@echo "=======================================================\n"
	@./debug/$(FBIN)

# just cleans release build directory
cleanRelease:
	rm -fv release/$(FBIN)
	rm -fv release/$(BBIN)

# just cleans debug build directory
cleanDebug:
	rm -fv debug/$(FBIN)
	rm -fv debug/$(BBIN)

# cleans all output directories
clean:
	rm -fv release/$(FBIN)
	rm -fv release/$(BBIN)
	@echo
	rm -fv debug/$(FBIN)
	rm -fv debug/$(BBIN)
