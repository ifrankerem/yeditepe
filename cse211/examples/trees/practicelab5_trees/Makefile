CXX      = g++
CXXFLAGS = -std=c++17 -Wall -g

# Question to test: make test Q=1 (default: all)
Q ?= all

.PHONY: all run test rules cozum clean

all: lab5 lab5_tests

# Starts the playground in main.cpp
run: lab5
	@./lab5

# Checks the rules, then runs the tests
test: rules lab5_tests
	@./lab5_tests $(Q); rc=$$?; if [ $$rc -ge 128 ]; then echo; echo "CRASH (segmentation fault?): the test on the last line crashed. A NULL pointer used with -> ?"; fi; true

# Tests the solution in cozum/ (only to check the tests themselves)
cozum: tests.cpp TreeProvided.cpp cozum/Tree.cpp Tree.h
	$(CXX) $(CXXFLAGS) -I. -o cozum_tests tests.cpp TreeProvided.cpp cozum/Tree.cpp
	@./cozum_tests $(Q) || true

rules:
	@if grep -nE '#include *<(vector|queue|stack|list|deque|map|set|unordered_map|unordered_set)>' Tree.cpp; then \
		echo "RULE BROKEN: no STL containers in Tree.cpp, use TreeNode pointers and the given Queue."; fi

lab5: main.o Tree.o TreeProvided.o
	$(CXX) $(CXXFLAGS) -o $@ $^

lab5_tests: tests.o Tree.o TreeProvided.o
	$(CXX) $(CXXFLAGS) -o $@ $^

%.o: %.cpp Tree.h
	$(CXX) $(CXXFLAGS) -c $<

clean:
	rm -f *.o lab5 lab5_tests cozum_tests *.exe
