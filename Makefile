CC=gcc
CFLAGS=-g -O3
SRC=srcs
BIN=bins
ASM=asms

SRCS=$(wildcard $(SRC)/*.c)
BINS=$(SRCS:$(SRC)/%.c=%)
ASMS = $(SRCS:$(SRC)/%.c=$(ASM)/%.s)

all: $(BINS)

asm: $(ASMS)
$(ASM)/%.s: $(SRC)/%.c
	$(CC) $(CFLAGS) -S $< -o $@

%: $(SRC)/%.c
	$(CC) $(CFLAGS) -o $(BIN)/$@ $<

clean:
	$(RM) $(BIN)/*
	$(RM) $(ASM)/*
	$(RM) core*
