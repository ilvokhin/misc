CXX ?= c++
CXXFLAGS ?= -std=c++23 -pedantic -Wall -O2

BIN = bin

.PHONY: all
all: $(BIN)/sstat

$(BIN)/sstat: sstat.cpp stream_stat.hpp | $(BIN)
	$(CXX) $(CXXFLAGS) $< -o $@

.PHONY: test
test: $(BIN)/stream_stat_test
	$(BIN)/stream_stat_test

$(BIN)/stream_stat_test: test/stream_stat_test.cpp stream_stat.hpp | $(BIN)
	$(CXX) $(CXXFLAGS) $< -lgtest -lgtest_main -o $@

$(BIN):
	mkdir -p $(BIN)

.PHONY: clean
clean:
	rm -rf $(BIN)
