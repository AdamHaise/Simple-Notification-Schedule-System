# comipler variables
C = gcc
# frontend flags
FFLAGS = -Wall -O2
# backend flags
BFLAGS = -Wall -lpthread -O2
# unit test flags
UTFLAGS = -Wall
# frontend files
FFILES = src/frontend/frontend.c src/frontend/MessageSender.c src/libraries/InputSanitizer.c
# backend files
BFILES = src/backend/backend.c src/backend/MessageReciever.c src/libraries/dynPrioQ.c
# unit test file
UTFILES = src/unit-tests/tests.c src/unit-tests/testHelper.c src/libraries/dynPrioQ.c src/libraries/InputSanitizer.c src/frontend/MessageSender.c src/backend/MessageReciever.c
# frontend binary name
FBIN = snss
# backend binary name
BBIN = snssDaemon
# unit test binary name
UTBIN = runTests
# the path for the backend binary used in debug mode for the frontend
DEBUG_PATH_TO_BBIN = $(shell pwd)/debug/$(BBIN)

.PHONY: debug release unit-test cleanDebug cleanRelease cleanUnitTest clean help

# make debug build: used for just compiling new code
debug: cleanDebug
	@mkdir -p debug
	@mkdir -p unit-test
	@echo '======================================================='
	@echo '============   Building Frontend Runner    ============'
	@echo '======================================================='
	@echo
	$(C) $(FFLAGS) -D'DEBUG' -D'DEBUG_PATH_TO_BBIN="$(DEBUG_PATH_TO_BBIN)"' $(FFILES) -o debug/$(FBIN)
	@echo
	@echo '======================================================='
	@echo '============  Building Background Runner   ============'
	@echo '======================================================='
	@echo
	$(C) $(BFLAGS) -D'DEBUG' $(BFILES) -o debug/$(BBIN)
	@echo
	@echo '======================================================='
	@echo '============      Building Unit Test       ============'
	@echo '======================================================='
	@echo
	$(C) $(UTFLAGS) $(UTFILES) -o unit-test/$(UTBIN)
	@echo
	@echo '======================================================='
	@echo '============         Unit Testing          ============'
	@echo '======================================================='
	@echo
	@./unit-test/$(UTBIN)
	@echo
	@echo '======================================================='
	@echo
	@echo 'Finished Building Debug!!!'

# make release build: builds binaries in /usr/local/bin directory
# requires sudo to build
release: cleanRelease
	@mkdir -p /usr/local/bin/snssDaemonStarter
	@echo '======================================================='
	@echo '============   Building Frontend Runner    ============'
	@echo '======================================================='
	@echo
	$(C) $(FFLAGS) $(FFILES) -o /usr/local/bin/$(FBIN)
	@echo
	@echo '======================================================='
	@echo '============  Building Background Runner   ============'
	@echo '======================================================='
	@echo
	$(C) $(BFLAGS) $(BFILES) -o /usr/local/bin/snssDaemonStarter/$(BBIN)
	@echo
	@echo '======================================================='
	@echo
	@echo 'Finished Building Release!!!'

# just for building the unit test binary
unit-test: cleanUnitTest
	@mkdir -p unit-test
	@echo '======================================================='
	@echo '============      Building Unit Test       ============'
	@echo '======================================================='
	@echo
	$(C) $(UTFLAGS) $(UTFILES) -o unit-test/$(UTBIN)
	@echo
	@echo '======================================================='
	@echo '============         Unit Testing          ============'
	@echo '======================================================='
	@echo
	@./unit-test/$(UTBIN)
	@echo
	@echo '======================================================='
	@echo
	@echo 'Finished Unit Test!!!'

# just cleans debug and unit test build directory
cleanDebug: cleanUnitTest
	@echo '======================================================='
	@echo '============        Cleaning Debug         ============'
	@echo '======================================================='
	@echo
	@rm -fv debug/$(FBIN)
	@rm -fv debug/$(BBIN)
	@echo

# just cleans release build directory
# requires sudo to clean
cleanRelease:
	@echo '======================================================='
	@echo '============       Cleaning Release        ============'
	@echo '======================================================='
	@echo
	@rm -fv /usr/local/bin/$(FBIN)
	@rm -fv /usr/local/bin/snssDaemonStarter/$(BBIN)
	@rm -dfv /usr/local/bin/snssDaemonStarter
	@echo

# cleans the unit test output directory of its binary
cleanUnitTest:
	@echo '======================================================='
	@echo '============      Cleaning Unit Test       ============'
	@echo '======================================================='
	@echo
	@rm -fv unit-test/$(UTBIN)
	@echo

# cleans all output directories
clean: cleanDebug cleanRelease cleanUnitTest
	@echo '======================================================='
	@echo
	@echo 'Cleaning All Builds Done!!!'

help:
	@printf '%-20s # builds debug\n' 'make'
	@printf '%-20s # builds debug\n' 'make debug'
	@printf '%-20s # builds release\n' 'make release'
	@printf '%-20s # builds unit test\n' 'make unit-test'
	@printf '%-20s # cleans up debug build\n' 'make cleanDebug'
	@printf '%-20s # cleans up release build\n' 'make cleanRelease'
	@printf '%-20s # cleans up unit test build\n' 'make cleanUnitTest'
	@printf '%-20s # cleans up all builds\n' 'make clean'
	@echo
	@echo 'Note: sudo is required for release, cleanRelease, and clean (if you want it to clean release build also)'
