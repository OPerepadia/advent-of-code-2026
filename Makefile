CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -Wformat=2

DAYS = $(wildcard day*)

$(DAYS): %: %/solution
	./$@/solution < $@/input.txt

%/solution: %/solution.cpp
	$(CXX) $(CXXFLAGS) $< -o $@

clean:
	rm -f day*/solution

.PHONY: $(DAYS) clean
