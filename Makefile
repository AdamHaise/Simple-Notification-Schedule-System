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
	@mkdir -p debug
	@echo '======================================================='
	@echo '============   Building Frontend Runner    ============'
	@echo '======================================================='
	@echo
	@$(C) $(FFLAGS) $(FFILES) -o debug/$(FBIN)
	@echo
	@echo '======================================================='
	@echo '============  Building Background Runner   ============'
	@echo '======================================================='
	@echo
	# @$(C) $(BFLAGS) $(BFILES) -o debug/$(BBIN)
	@echo
	@echo '======================================================='
	@echo '============      Building Unit Test       ============'
	@echo '======================================================='
	@echo
	@$(C) $(UTFLAGS) $(UTFILES) -o debug/$(UTBIN)
	@echo
	@echo '======================================================='
	@echo '============         Unit Testing          ============'
	@echo '======================================================='
	@echo
	@./debug/$(UTBIN)
	@echo
	@echo '======================================================='
	@echo
	@echo 'Finished Building Debug!!!'

# make release build: builds binaries in /usr/local/bin directory
# requires sudo to build
release: cleanRelease
	@echo '======================================================='
	@echo '============   Building Frontend Runner    ============'
	@echo '======================================================='
	@echo
	@$(C) $(FFLAGS) $(FFILES) -o /usr/local/bin/$(FBIN)
	@echo
	@echo '======================================================='
	@echo '============  Building Background Runner   ============'
	@echo '======================================================='
	@echo
	# @$(C) $(BFLAGS) $(BFILES) -o /usr/local/bin/$(BBIN)
	@echo
	@echo '======================================================='
	@echo
	@echo 'Finished Building Release!!!'

# just cleans debug build directory
cleanDebug:
	@echo '======================================================='
	@echo '============        Cleaning Debug         ============'
	@echo '======================================================='
	@echo
	@rm -fv debug/$(FBIN)
	@rm -fv debug/$(BBIN)
	@rm -fv debug/$(UTBIN)
	@echo

# just cleans release build directory
# requires sudo to clean
cleanRelease:
	@echo '======================================================='
	@echo '============       Cleaning Release        ============'
	@echo '======================================================='
	@echo
	@rm -fv /usr/local/bin/$(FBIN)
	@rm -fv /usr/local/bin/$(BBIN)
	@echo

# cleans all output directories
clean: cleanDebug cleanRelease
	@echo '=======================================================\n'
	@echo
	@echo 'Cleaning Release and Debug Builds Done!!!'
