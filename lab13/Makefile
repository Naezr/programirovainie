.PHONY: run

all: bin/lab

bin/lab: src/lab.cpp
	@mkdir -p $(@D)
	g++ $^ -o $@

run: bin/lab
	./$<