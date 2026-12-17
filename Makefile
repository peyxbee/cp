CC = gcc
AR = ar
CFLAGS = -g -O0 -Wall -Wextra

L1A = lab1/part1
L1B = lab1/part2
L2A = lab2/part1
L2B = lab2/part2
L2C = lab2/part3
L3 = lab3

ifeq ($(OS),Windows_NT)
    SHELL := cmd.exe
    .SHELLFLAGS := /C
    EXE := .exe
    SHLIB := dll
    PIC :=
    DL_LIB :=
else
    EXE :=
    SHLIB := so
    PIC := -fPIC
    DL_LIB := -ldl
endif

.DEFAULT_GOAL := all

.PHONY: all clean lab1 lab1_stages lab1_optim lab1_part2 lab1_part2_lib lab2 lab2_part1 lab2_part2 lab2_part3 lab3

all: lab1 lab2 lab3

# Laboratory 1

L1_STAGES = $(L1A)/program1.i $(L1A)/program1.s $(L1A)/program1.o \
            $(L1B)/program2.i $(L1B)/program2.s $(L1B)/program2.o

L1_OPT = $(L1A)/program1_O0.s $(L1A)/program1_O1.s \
         $(L1A)/program1_O2.s $(L1A)/program1_O3.s

L1_IO = $(L1B)/array_io.o $(L1B)/array_process.o
L1_LIB = $(L1B)/libarray.a
L1_DIRECT = $(L1B)/program2$(EXE) $(L1B)/program3$(EXE)
L1_LINKED = $(L1B)/program2_lib$(EXE) $(L1B)/program3_lib$(EXE)

lab1: lab1_stages lab1_optim $(L1A)/program1$(EXE) lab1_part2 lab1_part2_lib

lab1_stages: $(L1_STAGES)

lab1_optim: $(L1_OPT)

lab1_part2: $(L1_DIRECT)

lab1_part2_lib: $(L1_LINKED)

$(L1A)/program1.i: $(L1A)/program1.c
	$(CC) -E $< -o $@

$(L1A)/program1.s: $(L1A)/program1.c
	$(CC) $(CFLAGS) -S $< -o $@

$(L1A)/program1_O%.s: $(L1A)/program1.c
	$(CC) -O$* -S $< -o $@

$(L1A)/program1$(EXE): $(L1A)/program1.o
	$(CC) $^ -o $@

$(L1B)/program2.i: $(L1B)/program2.c $(L1B)/array_io.h $(L1B)/array_process.h
	$(CC) -E $< -o $@

$(L1B)/program2.s: $(L1B)/program2.c $(L1B)/array_io.h $(L1B)/array_process.h
	$(CC) $(CFLAGS) -S $< -o $@

$(L1B)/program2.o $(L1B)/program3.o: $(L1B)/array_io.h $(L1B)/array_process.h

$(L1B)/array_io.o: $(L1B)/array_io.h

$(L1B)/array_process.o: $(L1B)/array_process.h

$(L1B)/program2$(EXE): $(L1B)/program2.o $(L1_IO)
	$(CC) $^ -o $@

$(L1B)/program3$(EXE): $(L1B)/program3.o $(L1_IO)
	$(CC) $^ -o $@

$(L1_LIB): $(L1_IO)
	$(AR) rcs $@ $^

$(L1B)/program2_lib$(EXE): $(L1B)/program2.o $(L1_LIB)
	$(CC) $^ -o $@

$(L1B)/program3_lib$(EXE): $(L1B)/program3.o $(L1_LIB)
	$(CC) $^ -o $@

# Laboratory 2

L2_LIB = $(L2C)/libstr.a

lab2: lab2_part1 lab2_part2 lab2_part3

lab2_part1: $(L2A)/task_1$(EXE)

lab2_part2: $(L2B)/task_2$(EXE)

lab2_part3: $(L2C)/task_3$(EXE)

$(L2A)/task_1$(EXE): $(L2A)/task_1.o
	$(CC) $^ -o $@

$(L2B)/task_2.o $(L2B)/str_io.o: $(L2B)/str_io.h

$(L2B)/task_2$(EXE): $(L2B)/task_2.o $(L2B)/str_io.o
	$(CC) $^ -o $@

$(L2C)/task_3.o $(L2C)/str_io.o: $(L2C)/str_io.h

$(L2_LIB): $(L2C)/str_io.o
	$(AR) rcs $@ $^

$(L2C)/task_3$(EXE): $(L2C)/task_3.o $(L2_LIB)
	$(CC) $^ -o $@

# Laboratory 3

L3_LIBS = $(L3)/libmatrix.$(SHLIB) $(L3)/libarray.$(SHLIB)

lab3: $(L3)/main$(EXE) $(L3_LIBS)

$(L3)/matrix.o: $(L3)/matrix.h

$(L3)/array.o: $(L3)/array.h

$(L3)/main.o $(L3)/dloader.o: $(L3)/dloader.h

$(L3)/libmatrix.$(SHLIB): $(L3)/matrix.o
	$(CC) -shared $^ -o $@

$(L3)/libarray.$(SHLIB): $(L3)/array.o
	$(CC) -shared $^ -o $@

$(L3)/main$(EXE): $(L3)/main.o $(L3)/dloader.o
	$(CC) $^ $(DL_LIB) -o $@

# Common compilation rule

%.o: %.c
	$(CC) $(CFLAGS) $(PIC) -c $< -o $@

# Remove generated files only

ARTIFACTS = $(L1_STAGES) $(L1_OPT) $(L1_IO) $(L1_LIB) $(L1_DIRECT) $(L1_LINKED) \
            $(L1A)/program1$(EXE) $(L1B)/program3.o \
            $(L2A)/task_1.o $(L2A)/task_1$(EXE) \
            $(L2B)/task_2.o $(L2B)/str_io.o $(L2B)/task_2$(EXE) \
            $(L2C)/task_3.o $(L2C)/str_io.o $(L2C)/task_3$(EXE) $(L2_LIB) \
            $(L3)/main.o $(L3)/dloader.o $(L3)/array.o $(L3)/matrix.o \
            $(L3)/main$(EXE) $(L3_LIBS)

clean:
ifeq ($(OS),Windows_NT)
	-del /Q $(subst /,\,$(ARTIFACTS)) 2>NUL
else
	rm -f $(ARTIFACTS)
endif