CXX      = g++
CXXFLAGS = -O2 -std=c++17 -Wall -Wextra
BIN      = bin
SRC      = src/closest.hpp src/gen.hpp

all: $(BIN)/closest $(BIN)/gen_tests $(BIN)/test_correct $(BIN)/bench $(BIN)/plot

$(BIN)/closest: src/main.cpp $(SRC)
	@mkdir -p $(BIN)
	$(CXX) $(CXXFLAGS) $< -o $@

$(BIN)/%: src/%.cpp $(SRC)
	@mkdir -p $(BIN)
	$(CXX) $(CXXFLAGS) $< -o $@

test: $(BIN)/test_correct
	./$(BIN)/test_correct tests/small

tests-data: $(BIN)/gen_tests
	@mkdir -p tests/data
	./$(BIN)/gen_tests tests/data --max-n 100000

tests-data-large: $(BIN)/gen_tests
	@mkdir -p tests/data_large
	./$(BIN)/gen_tests tests/data_large --max-n 1000000

bench: $(BIN)/bench
	@mkdir -p results
	./$(BIN)/bench results/raw.csv

plot: $(BIN)/plot
	./$(BIN)/plot results/raw.csv results/plots

clean:
	rm -rf $(BIN)

.PHONY: all test tests-data tests-data-large bench plot clean
