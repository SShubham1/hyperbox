CC = gcc
CFLAGS = -Wall -Wextra -g
LIBS = -lm

# Coverage Flags (Needed for gcov)
COV_FLAGS = -fprofile-arcs -ftest-coverage

# Targets
all: box ball hyperbox

box: box.c
	$(CC) $(CFLAGS) box.c -o box $(LIBS)

ball: ball.c
	$(CC) $(CFLAGS) ball.c -o ball $(LIBS)

# Compiles with instrumentation for coverage
hyperbox: hyperbox.c
	$(CC) $(CFLAGS) $(COV_FLAGS) hyperbox.c -o hyperbox $(LIBS)

clean:
	rm -f box ball hyperbox *.gcno *.gcda *.gcov