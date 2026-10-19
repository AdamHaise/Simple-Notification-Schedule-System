# comipler variables
C = gcc
# frontend flags
FFLAGS = -Wall
# backend flags
BFLAGS = -Wall -lpthread
# unit test flags
UTFLAGS = -Wall
# frontend files
FFILES = src/frontend/main.c src/libraries/dynPrioQ.c src/libraries/InputSanitizer.c
# backend files
BFILES = <REPLACE LATER>
# unit test file
UTFILES = src/unit-tests/tests.c src/libraries/dynPrioQ.c src/libraries/InputSanitizer.c
# frontend binary name
FBIN = snss
# backend binary name
BBIN = snssDaemonStarter
# unit test binary name
UTBIN = runTests

.PHONY: main debug cleanRelease cleanDebug clean 

# make debug build: used for just compiling new code
debug: cleanDebug
	mkdir -p debug
	$(C) $(FFLAGS) $(FFILES) -o debug/$(FBIN)
	# $(C) $(BFLAGS) $(BFILES) -o debug/$(BBIN)
	$(C) $(UTFLAGS) $(UTFILES) -o debug/$(UTBIN)
	@echo
	@echo '======================================================='
	@echo
	@echo 'Finished Building Debug!!!'

# make release build: builds binaries in /usr/local/bin directory
# requires sudo to build
release: cleanRelease
	$(C) $(FFLAGS) $(FFILES) -o /usr/local/bin/$(FBIN)
	# $(C) $(BFLAGS) $(BFILES) -o /usr/local/bin/$(BBIN)
	@echo
	@echo '======================================================='
	@echo
	@echo 'Finished Building Release!!!'

# just cleans debug build directory
cleanDebug:
	rm -fv debug/$(FBIN)
	rm -fv debug/$(BBIN)
	rm -fv debug/$(UTBIN)

# just cleans release build directory
# requires sudo to clean
cleanRelease:
	rm -fv /usr/local/bin/$(FBIN)
	rm -fv /usr/local/bin/$(BBIN)

# cleans all output directories
clean:
	@echo 'Cleaning Release Build'
	rm -fv /usr/local/bin/$(FBIN)
	rm -fv /usr/local/bin/$(BBIN)
	@echo
	@echo 'Cleaning Debug Build'
	rm -fv debug/$(FBIN)
	rm -fv debug/$(BBIN)
	rm -fv debug/$(UTBIN)
	@echo
	@echo '=======================================================\n'
	@echo
	@echo 'Cleaning Release and Debug Builds Done!!!'
