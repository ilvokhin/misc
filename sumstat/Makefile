BIN = bin

.PHONY: all
all: $(BIN)/sumstat

$(BIN)/sumstat: sumstat.go | $(BIN)
	go build -o $(BIN)/sumstat sumstat.go

.PHONY: test
test: $(wildcard *.go)
	go test

.PHONY: format
format: $(wildcard *.go)
	go fmt

$(BIN):
	mkdir -p $(BIN)

.PHONY: clean
clean:
	rm -rf $(BIN)
