CC = gcc
CFLAGS = -Wall -g -Iinclude
SRCDIR = src
INCDIR = include
BINDIR = bin
SOURCES = $(SRCDIR)/main.c $(SRCDIR)/customer.c $(SRCDIR)/event.c $(SRCDIR)/queue.c $(SRCDIR)/stats.c $(SRCDIR)/teller.c
OBJECTS = $(SOURCES:$(SRCDIR)/%.c=$(BINDIR)/%.o)
TARGET = $(BINDIR)/qSim

.PHONY: all clean

all: $(TARGET)

$(TARGET): $(OBJECTS)
	$(CC) $(CFLAGS) -o $@ $(OBJECTS) -lm

$(BINDIR)/%.o: $(SRCDIR)/%.c | $(BINDIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(BINDIR):
	mkdir -p $(BINDIR)

clean:
	rm -rf $(BINDIR)

test: $(TARGET)
	$(TARGET) 100 4 60 2.3
	$(TARGET) 50 3 30 1.5
	$(TARGET) 200 5 120 3.0
