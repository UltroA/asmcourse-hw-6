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
OBJECT_OUTPUT_DIR := build/objects
BUILD_OUTPUT_DIR := build

.PHONY: all clean test

all: clean create_build_dir build_asm build_c integral

create_build_dir:
	@mkdir --parents $(OBJECT_OUTPUT_DIR)

# билд nasm файла
build_asm: $(OBJECT_OUTPUT_DIR)/math.o

$(OBJECT_OUTPUT_DIR)/math.o: utils/math.asm
	$(NASM) $(NASMFLAGS) -o $@ $<

# билд C файлов
build_c: $(OBJECT_OUTPUT_DIR)/help.o $(OBJECT_OUTPUT_DIR)/functinos.o

$(OBJECT_OUTPUT_DIR)/help.o: utils/help.c utils/help.h
	$(CC) $(CFLAGS) -c $< -o $@

$(OBJECT_OUTPUT_DIR)/functinos.o: utils/functinos.c utils/functinos.h
	$(CC) $(CFLAGS) -c $< -o $@

# билд основной программы и линковка
integral: integral.c $(OBJECT_OUTPUT_DIR)/math.o $(OBJECT_OUTPUT_DIR)/help.o $(OBJECT_OUTPUT_DIR)/functinos.o
	$(CC) $(CFLAGS) -o $(BUILD_OUTPUT_DIR)/$@ $^ $(LDLIBS)

# Удаление предыдущих билдов файлов
clean:
	rm -rf $(BUILD_OUTPUT_DIR)

# Тестирование функций root и integral.
# Тестовые функции (4=sin, 5=cos, 6=x^2) заданы в integral.c.
test: integral
	@echo "\nТест нахождения корня уравнения g(x) = f(x)"
	./$(BUILD_OUTPUT_DIR)/integral --test-root 4:5:0.5:1.0:0.0001:0.785398
	./$(BUILD_OUTPUT_DIR)/integral --test-root 5:6:0.5:1.0:0.0001:0.824132
	./$(BUILD_OUTPUT_DIR)/integral --test-root 4:6:0.7:1.0:0.0001:0.876726
	@echo "\nТест нахождения определенного интеграла"
	./$(BUILD_OUTPUT_DIR)/integral --test-integral 4:0.0:3.14159265:0.0001:2.0
	./$(BUILD_OUTPUT_DIR)/integral --test-integral 5:0.0:1.5707963:0.0001:1.0
	./$(BUILD_OUTPUT_DIR)/integral --test-integral 6:0.0:3.0:0.0001:9.0
	@cd ..
