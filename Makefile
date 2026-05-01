CC := gcc
NASM ?= nasm
CFLAGS += -O2 -g -m32 -no-pie -fno-pie -std=gnu99 -Wall \
	-Werror -Wformat-security -Wignored-qualifiers -Winit-self \
	-Wswitch-default -Wpointer-arith -Wtype-limits -Wempty-body \
	-Wstrict-prototypes -Wold-style-declaration -Wold-style-definition \
	-Wmissing-parameter-type -Wmissing-field-initializers -Wnested-externs \
	-Wstack-usage=4096 -Wmissing-prototypes -Wfloat-equal -Wabsolute-value \
	-fsanitize=undefined -fsanitize-undefined-trap-on-error
NASMFLAGS = -f elf32
LDLIBS = -lm


.PHONY: all clean
all: integral

# билд nasm файла
utils/math.o: utils/math.asm
	$(NASM) $(NASMFLAGS) -o $@ $<

# билд C файлов
utils/help.o: utils/help.c utils/help.h
	$(CC) $(CFLAGS) -c $< -o $@

utils/functinos.o: utils/functinos.c utils/functinos.h
	$(CC) $(CFLAGS) -c $< -o $@

# билд основной программы и линковка
integral: integral.c utils/math.o utils/help.o utils/functinos.o
	$(CC) $(CFLAGS) -o $@ $^ $(LDLIBS)


# Удаление предыдущих билдов файлов
clean:
	rm -f utils/*.o integral
