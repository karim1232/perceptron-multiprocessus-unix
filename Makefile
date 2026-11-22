CC     = gcc
CFLAGS = -Wall -Wextra
LDLIBS = -lm

OBJ = main.o processus.o perceptron.o donnee.o ipc.o

perceptron: $(OBJ)
	$(CC) $(CFLAGS) -o $@ $^ $(LDLIBS)

main.o:       main.c processus.h perceptron.h ipc.h
processus.o:  processus.c processus.h donnee.h perceptron.h ipc.h
perceptron.o: perceptron.c perceptron.h
donnee.o:     donnee.c donnee.h perceptron.h
ipc.o:        ipc.c ipc.h

%.o: %.c
	$(CC) $(CFLAGS) -c $<

clean:
	rm -f *.o perceptron
