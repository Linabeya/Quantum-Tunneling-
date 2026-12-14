CC = gcc
CFLAGS = -Wall -Wextra -pedantic -std=c99 -Werror=vla 
LDLIBS  = -lm

#main: main.c
#	$(CC) $(CFLAGS) main.c -o main $(LDFLAGS)


#Executable file name
APP_EXE = QT

#Source files
MAIN = main.c
SOURCES = $(filter-out src/$(MAIN), $(wildcard src/*.c))

#Object files
OBJECTS  = $(SOURCES:src/%.c=build/%.o)
MAIN_OBJ = build/$(MAIN:.c=.o)


#Dependencies
DEPS = $(OBJECTS:.o=.d) $(MAIN_OBJ:.o=.d)

.PHONY: all clean

all: bin/$(APP_EXE)


bin/$(APP_EXE): $(OBJECTS) $(MAIN_OBJ) | bin
	$(CC) $^ $(LDFLAGS) $(LDLIBS) -o $@

build/%.o: src/%.c | build
	$(CC) $(CFLAGS) -I include -c $< -o $@


build bin : 
	mkdir -p $@


clean_all:
	rm -rf build bin 

clean:
	rm -rf build

-include $(DEPS)