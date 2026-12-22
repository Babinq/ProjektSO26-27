CXX = g++
CXXFLAGS = -Wall -Wextra -std=c++17 -Iinclude
PROGRAMY = main dyrektor kasjer pracownik_tech zwiedzajacy
CELE = $(addprefix bin/,$(PROGRAMY))

all: $(CELE)

bin/%: src/%.cpp src/logger.cpp src/ipc.cpp include/logger.h include/definicje.h include/ipc.h 
	@mkdir -p bin logs
	$(CXX) $(CXXFLAGS) $< src/logger.cpp src/ipc.cpp -o $@

clean:
	rm -f $(CELE)