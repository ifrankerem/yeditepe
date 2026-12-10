CC = gcc
CFLAGS = -Wall
OBJS = main.o stats.o hello.o

app: $(OBJS)
	$(CC) $(OBJS) -o $@

main.o: main.c stats.h hello.h
	$(CC) $(CFLAGS) -c $<

stats.o: stats.c stats.h
	$(CC) $(CFLAGS) -c $<

hello.o: hello.c hello.h
	$(CC) $(CFLAGS) -c $<

run: app
	./app

clean:
	rm -f $(OBJS) app

.PHONY: run clean
