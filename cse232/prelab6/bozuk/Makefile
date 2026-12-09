CC = gcc
CFLAGS = -Wall
OBJS = main.o shapes.o util.o

app: $(OBJS)
	$(CC) $< -o $@

main.o: main.c shapes.h util.h
	$(CC) $(CFLAGS) -c $<

shapes.o: shapes.c shape.h
	$(CC) $(CFLAGS) -c $<

util.o: util.c util.h shapes.h
    $(CC) $(CFLAGS) -c $<

run: app
	./app

clean:
	rm -f $(OBJS) app

.PHONY: run clean
