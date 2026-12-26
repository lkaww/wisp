CC = clang
CFLAGS = -march=x86-64 -O2 -Wall -I./include

VPATH = src:src/frontend:src/backend

OBJ = \
obj/main.o \
obj/lexer.o \
obj/parser.o \
obj/ast_builder.o \
obj/asm_gen_linux.o

wisp: $(OBJ)
	$(CC) $(CFLAGS) $(OBJ) -o $@

obj/%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJ)