CC = gcc
CFLAGS = -fopenmp -Wall -Wextra -O3
TARGETS = ex1_threads ex2_pi_race_buggy ex3_false_sharing ex4_matvec

all: $(TARGETS) solutions

ex1_threads: exercises/ex1_threads.c
	$(CC) $(CFLAGS) $< -o $@

ex2_pi_race_buggy: exercises/ex2_pi_race_buggy.c
	$(CC) $(CFLAGS) $< -o $@

ex3_false_sharing: exercises/ex3_false_sharing.c
	$(CC) $(CFLAGS) $< -o $@

ex4_matvec: exercises/ex4_matvec.c
	$(CC) $(CFLAGS) $< -o $@

solutions: solutions/ex2_pi_solution.c
	$(CC) $(CFLAGS) $< -o solutions/ex2_pi_solution

clean:
	rm -f $(TARGETS) solutions/ex2_pi_solution *.o

.PHONY: all clean solutions
