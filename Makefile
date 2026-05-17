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

OBJECTS = $(OBJECT_OUTPUT_DIR)/math.o $(OBJECT_OUTPUT_DIR)/help.o $(OBJECT_OUTPUT_DIR)/functinos.o

ifdef SPEC_FILE
ASM_SRC := build/math_rpn.asm
ROOT_A := $(shell awk 'NR==1{print $$1}' $(SPEC_FILE))
ROOT_B := $(shell awk 'NR==1{print $$2}' $(SPEC_FILE))
CFLAGS += -DROOT_A=$(ROOT_A) -DROOT_B=$(ROOT_B)
else
ASM_SRC := utils/math_base.asm
endif

.PHONY: all clean test build_codegen gen_asm

ifdef SPEC_FILE
all: clean create_build_dir build_codegen gen_asm build_asm build_c integral integral_newton
build_asm: gen_asm
else
all: clean create_build_dir build_asm build_c integral integral_newton
endif

create_build_dir:
	@mkdir --parents $(OBJECT_OUTPUT_DIR)

# компиляция кодогена
CODEGEN_BIN := $(BUILD_OUTPUT_DIR)/codegen

build_codegen: | create_build_dir
	$(CC) -O2 -std=gnu99 -o $(CODEGEN_BIN) codegen.c utils/cg/gen.c utils/cg/RPN.c

gen_asm: build_codegen
	cp $(SPEC_FILE) text.txt
	./$(CODEGEN_BIN)
	mv out.asm $(ASM_SRC)
	@rm -f text.txt

# билд nasm файла
build_asm: $(OBJECT_OUTPUT_DIR)/math.o
$(OBJECT_OUTPUT_DIR)/math.o: $(ASM_SRC)
	$(NASM) $(NASMFLAGS) -o $@ $<

# билд C файлов
build_c: $(OBJECT_OUTPUT_DIR)/help.o $(OBJECT_OUTPUT_DIR)/functinos.o
$(OBJECT_OUTPUT_DIR)/help.o: utils/help.c utils/help.h
	$(CC) $(CFLAGS) -c $< -o $@
$(OBJECT_OUTPUT_DIR)/functinos.o: utils/functinos.c utils/functinos.h
	$(CC) $(CFLAGS) -c $< -o $@

# билд основной программы — метод хорд (по умолчанию)
integral: integral.c $(OBJECTS)
	$(CC) $(CFLAGS) -o ./$@ $^ $(LDLIBS)

# билд основной программы — метод Ньютона
integral_newton: integral.c $(OBJECTS)
	$(CC) $(CFLAGS) -DNEWTON -o ./$@ $^ $(LDLIBS)

# Удаление предыдущих билдов файлов
clean:
	rm -rf $(BUILD_OUTPUT_DIR) integral_newton integral utils/math_rpn.asm

# Тестирование функций root и integral.
# Тестовые функции (4=sin, 5=cos, 6=x^2) заданы в integral.c.
test: integral integral_newton
	@echo "\nТест нахождения корня уравнения g(x) = f(x) [хорды]"
	./integral --test-root 4:5:0.5:1.0:0.0001:0.785398
	./integral --test-root 5:6:0.5:1.0:0.0001:0.824132
	./integral --test-root 4:6:0.7:1.0:0.0001:0.876726
	@echo "\nТест нахождения корня уравнения g(x) = f(x) [Ньютон]"
	./integral_newton --test-root 4:5:0.5:1.0:0.0001:0.785398
	./integral_newton --test-root 5:6:0.5:1.0:0.0001:0.824132
	./integral_newton --test-root 4:6:0.7:1.0:0.0001:0.876726
	@echo "\nТест нахождения определенного интеграла"
	./integral --test-integral 4:0.0:3.14159265:0.0001:2.0
	./integral --test-integral 5:0.0:1.5707963:0.0001:1.0
	./integral --test-integral 6:0.0:3.0:0.0001:9.0
