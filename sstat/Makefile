BIN = bin

.PHONY: all
all: $(BIN)/sstat

$(BIN)/sstat: sstat.go | $(BIN)
	go build -o $(BIN)/sstat sstat.go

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
