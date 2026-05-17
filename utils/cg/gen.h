#pragma once

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define PI 3.14159265358979

typedef struct {
    double value;
    char label[64];
} constStruct;

/* Глобальные переменные, shared между gen.c и codegen.c */
extern constStruct constTable[256];
extern int constCount;
extern FILE *out;
extern int asmDepth;

/**
 * @brief Собирает все числовые константы из строки в таблицу constTable
 * @param line строка в формате ОПЗ
**/
void collectConsts(char *line);

/**
 * @brief Генерирует x87 FPU инструкции для выражения в ОПЗ
 * @param line строка в формате ОПЗ
 * @return 1 если успешно, 0 если строка пустая
**/
int genRPN(char *line);

/**
 * @brief Проверяет, является ли токен арифметическим оператором
 * @param c токен
**/
int isoperand(const char *c);

/**
 * @brief Проверяет, является ли токен именем математической функции
 * @param c токен
**/
int isFunc(const char *c);
