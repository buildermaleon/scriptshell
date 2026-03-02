CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -O2
LDFLAGS = -lreadline -lhistory

TARGET = scriptshell
SRC = src/main.c

.PHONY: all clean install

all: $(TARGET)

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) -o $@ $(SRC) $(LDFLAGS)

clean:
	rm -f $(TARGET) *.o

install: $(TARGET)
	cp $(TARGET) /usr/local/bin/
