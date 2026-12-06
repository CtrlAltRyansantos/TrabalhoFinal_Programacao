
CFLAGS = -ansi -pedantic

SRC = $(wildcard src/*.c)

OBJ = $(patsubst src/%.c, build/%.o, $(SRC))

TARGET = bin/main.exe

$(TARGET): $(OBJ)
	mkdir -p bin
	mkdir -p outputs
	gcc $(CFLAGS) $(OBJ) -o $(TARGET)

all: $(TARGET)

build/%.o: src/%.c
	mkdir -p build
	gcc -Iinclude -MMD -MP -c $< -o $@

-include $(OBJ:.o=.d)

run: all
	$(TARGET)

clean:
	rm -rf build bin outputs

test: $(TARGET)
	bash teste_automatizado.sh


.PHONY: all run clean test
