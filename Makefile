CC=clang++
CCFLAGS=-Iinclude -std=c++20

BSRC=src/bf/bf.cpp
BOUT=bin/bf.exe
ASRC=src/bfasm/bfasm_main.cpp
AOUT=bin/bfasm.exe
CSRC=src/cbfc/cbfc.cpp
COUT=bin/cbfc.exe

all: bf bfasm cbfc

bf:
	$(CC) $(BSRC) -o $(BOUT) $(CCFLAGS)
bfasm:
	$(CC) $(ASRC) -o $(AOUT) $(CCFLAGS)
cbfc:
	$(CC) $(CSRC) -o $(COUT) $(CCFLAGS)

cbfc_asm:
	$(COUT) test.c -o test.bf -S
cbfc_run:
	$(COUT) test.c -o test.bf
	$(BOUT) test.bf -dbgend
bfasm_run:
	$(COUT) test.asm -o test.bf

cbfc_test: cbfc cbfc_run
bfasm_test: bfasm bfasm_run