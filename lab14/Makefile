.PHONY: runlab clean

ARGS = -Wall -Wextra
BINS = bin/lab1 bin/lab2

all: $(BINS)

bin/lab%: src/lab%.cpp
	@mkdir -p $(@D)
	g++ $(ARGS) $^ -o $@

run%: bin/lab%
	./$<

clean:
	rm -rf $(BINS)
