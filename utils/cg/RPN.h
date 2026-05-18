#pragma once

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "gen.h"

typedef enum { NODE_NUM, NODE_VAR, NODE_BINOP, NODE_FUNC } NodeType;

typedef struct Node {
    NodeType type;
    double value;
    char op[8];
    struct Node *left;
    struct Node *right;
    struct Node *arg;
} Node;

/**
 * @brief Разбирает строку в ОПЗ и строит дерево выражения
 * @param line строка в формате ОПЗ
 * @return корень построенного дерева
**/
Node *parseRPN(const char *line);

/**
 * @brief Символически дифференцирует дерево выражения по x
 * @param n корень дерева
 * @return корень нового дерева — производной
**/
Node *diff(Node *n);

/**
 * @brief Упрощает дерево выражения по алгебраическим правилам.
*         Работает на месте: может освободить поддеревья и вернуть
*         другой узел. Всегда используйте возвращаемое значение:
* @param n корень дерева
* @return корень упрощённого дерева
**/
Node *simplify(Node *n);

/**
 * @brief Сериализует дерево выражения обратно в строку ОПЗ
 * @param n корень дерева
 * @param buf буфер для результата
 * @param pos текущая позиция записи в буфере
 * @param bufsize размер буфера
**/
void treeToRPN(Node *n, char *buf, int *pos, int bufsize);

/**
 * @brief Рекурсивно освобождает память дерева
 * @param n корень дерева
**/
void freeNode(Node *n);
