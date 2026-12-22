CXXFLAGS ?= -std=c++11 -O2 -Wall -Wextra -Werror -pedantic
SKETCHES := $(wildcard sketches/*)
FQBN ?= arduino:avr:uno

.PHONY: test uno

test:
	@mkdir -p build
	@set -e; for src in tests/*.cpp; do \
		exe=build/$$(basename "$$src" .cpp); \
		$(CXX) $(CXXFLAGS) -Itests/mock "$$src" -o "$$exe"; \
		"$$exe"; echo "OK  $$src"; \
	done

uno:
	@set -e; for sketch in $(SKETCHES); do \
		arduino-cli compile --fqbn $(FQBN) --warnings all "$$sketch"; \
	done
