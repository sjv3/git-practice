.PHONY: clean

COMPILER = g++
CFLAGS = -std=c++20 -O3
LINKER = $(COMPILER) -lm
EXEC = HW8
OBJ = HW8.o
all: $(EXEC)
HW8.o: HW8.cpp ls_set.h
	$(COMPILER) $(CFLAGS) -c $< -o $@
$(EXEC): $(OBJ)
	$(LINKER) -o $@ $^
clean:
	rm -f $(OBJ) $(EXEC)
