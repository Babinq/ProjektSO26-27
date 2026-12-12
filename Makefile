CXX = g++
CXXFLAGS = -Wall -Wextra -std=c++17 -Iinclude
PROGRAMY = main dyrektor kasjer pracownik_tech zwiedzajacy
CELE = $(addprefix bin/,$(PROGRAMY))

all: $(CELE)

bin/%: src/%.cpp include/definicje.h
	@mkdir -p bin
	$(CXX) $(CXXFLAGS) $< -o $@

clean:
	rm -f $(CELE)