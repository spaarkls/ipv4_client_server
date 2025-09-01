CC=g++
CFLAGS= -std=c++17
LIBS=-lpthread
EXEC_FILE=gen-app

all: install

install: main.o helper.o exceptions.o server.o client.o
	$(CC) $(CFLAGS) $^ -o $(EXEC_FILE)

main.o: main.cpp src/helper.h
	$(CC) -c $(CFLAGS) main.cpp -o $@

helper.o: src/helper.cpp src/helper.h
	$(CC) -c $(CFLAGS) src/helper.cpp -o $@

exceptions.o: src/exceptions/exceptions.cpp src/exceptions/exceptions.h
	$(CC) -c $(CFLAGS) src/exceptions/exceptions.cpp -o $@

server.o: src/server/server.cpp src/server/server.h
	$(CC) -c $(CFLAGS) src/server/server.cpp -o $@

client.o: src/client/client.cpp src/client/client.h
	$(CC) -c $(CFLAGS) src/client/client.cpp -o $@


clean:
	rm -rf *.o gen-app