CC     = gcc
CFLAGS = -Wall -std=c11
SRC    = src/main.c src/assembler.c src/pass1.c src/pass2.c \
         src/statement.c src/intfile.c src/optab.c src/symtab.c
TARGET = sicasm

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) -o $(TARGET) $(SRC)

.PHONY: run clean
run: $(TARGET)
	./$(TARGET) samples/copy.asm
	./$(TARGET) samples/sum.asm
	-./$(TARGET) samples/errors.asm

clean:
	rm -f $(TARGET) samples/*.int samples/*.lst samples/*.obj
