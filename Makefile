CC ?= cc

ski: ski.c
	$(CC) -static -o $@ $<
