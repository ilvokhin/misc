BIN = bin

.PHONY: all
all: $(BIN)/sstat

$(BIN)/sstat: sstat.go | $(BIN)
	go build -o $(BIN)/sstat sstat.go

.PHONY: test
test: sstat.go sstat_test.go
	go test

$(BIN):
	mkdir -p $(BIN)

.PHONY: clean
clean:
	rm -rf $(BIN)
