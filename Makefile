CC ?= cc

ski: ski.c
	$(CC) -o $@ $<
