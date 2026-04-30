CFLAGS ?= -O2 -g

CFLAGS += -std=gnu99

CFLAGS += -Wall -Werror -Wformat-security -Wignored-qualifiers -Winit-self \
	-Wswitch-default -Wpointer-arith -Wtype-limits -Wempty-body \
	-Wstrict-prototypes -Wold-style-declaration -Wold-style-definition \
	-Wmissing-parameter-type -Wmissing-field-initializers -Wnested-externs \
	-Wstack-usage=4096 -Wmissing-prototypes -Wfloat-equal -Wabsolute-value

CFLAGS += -fsanitize=undefined -fsanitize-undefined-trap-on-error

CC += -m32 -no-pie -fno-pie
LDLIBS = -lm

NASM = nasm
NASMFLAGS = -f elf32

.PHONY: all clean
all: integral

# билд nasm файлов
utils/f1.o: utils/f1.asm
	$(NASM) $(NASMFLAGS) -o $@ $<

utils/f2.o: utils/f2.asm
	$(NASM) $(NASMFLAGS) -o $@ $<

utils/f3.o: utils/f3.asm
	$(NASM) $(NASMFLAGS) -o $@ $<

# билд C файлов
utils/help.o: utils/help.c utils/help.h
	$(CC) $(CFLAGS) -c $< -o $@

utils/functinos.o: utils/functinos.c utils/functinos.h
	$(CC) $(CFLAGS) -c $< -o $@

# билд основной программы и линковка
integral: integral.c utils/f1.o utils/f2.o utils/f3.o utils/help.o utils/functinos.o
	$(CC) $(CFLAGS) -o $@ $^ $(LDLIBS)


# Удаление предыдущих билдов файлов
clean:
	rm -f utils/*.o integral
