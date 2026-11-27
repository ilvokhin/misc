CXX ?= c++
CXXFLAGS ?= -std=c++23 -pedantic -Wall -O2

BIN = bin

.PHONY: all
all: $(BIN)/sstat

$(BIN)/sstat: sstat.cpp stream_stat.hpp | $(BIN)
	$(CXX) $(CXXFLAGS) $< -o $@

$(BIN):
	mkdir -p $(BIN)

.PHONY: clean
clean:
	rm -rf $(BIN)
