#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "./utils/cg/gen.h"
#include "./utils/cg/RPN.h"

#define NUMBER 1
#define VARIABLE 0
#define PI 3.14159265358979
// Интересно, я правильно вспомнил
// UPD: ДА ХАХАХХААХАХАХАХАХХА

int main(void) {
    FILE *file = fopen("text.txt", "r");

    char lines[16][256];
    int lineCount = 0;

    while (lineCount < 16 && fgets(lines[lineCount], 256, file))
        lineCount++;
    fclose(file);

    int funcCount = lineCount - 1;

    char copies[16][256];
    for (int i = 0; i < funcCount; i++)
        strcpy(copies[i], lines[i+1]);

    for (int i = 0; i < funcCount; i++) {
        char tmp[256];
        strcpy(tmp, copies[i]);
        collectConsts(tmp);
    }

#define DERIV_BUF 65536
    char (*derivRPN)[DERIV_BUF] = calloc(funcCount, DERIV_BUF);

    for (int i = 0; i < funcCount; i++) {
        Node *tree  = parseRPN(lines[i + 1]);
        Node *dtree = diff(tree);
        dtree = simplify(dtree);

        int pos = 0;
        treeToRPN(dtree, derivRPN[i], &pos, DERIV_BUF);

        char *tmp = malloc(DERIV_BUF);
        strcpy(tmp, derivRPN[i]);
        collectConsts(tmp);
        free(tmp);

        freeNode(tree);
        freeNode(dtree);
    }

    out = fopen("out.asm", "w");

    fprintf(out, "global ");
    for (int i = 0; i < funcCount; i++) {
        if (i) fprintf(out, ", ");
        fprintf(out, "f%d", i + 1);
    }

    for (int i = 0; i < funcCount; i++)
        fprintf(out, ", fl%d", i + 1);

    fprintf(out, "\n");

    fprintf(out, "section .data\n");
    for (int i = 0; i < constCount; i++) {
        double v = constTable[i].value;
        if (v == (long long) v)
            fprintf(out, "\t%s: dq %.1f\n", constTable[i].label, v);
        else
            fprintf(out, "\t%s: dq %.17g\n", constTable[i].label, v);
    }

    fprintf(out, "section .text\n");

    for (int i = 0; i < funcCount; i++) {
        fprintf(out, "f%d:\n", i + 1);
        fprintf(out, "\tpush ebp\n");
        fprintf(out, "\tmov ebp, esp\n");
        genRPN(copies[i]);
        asmDepth = 0;
        fprintf(out, "\tpop ebp\n");
        fprintf(out, "\tret\n");
    }

    for (int i = 0; i < funcCount; i++) {
        fprintf(out, "fl%d:\n", i + 1);
        fprintf(out, "\tpush ebp\n");
        fprintf(out, "\tmov ebp, esp\n");
        genRPN(derivRPN[i]);
        asmDepth = 0;
        fprintf(out, "\tpop ebp\n");
        fprintf(out, "\tret\n");
    }

    free(derivRPN);

    fprintf(out, "section .note.GNU-stack noalloc noexec nowrite progbits\n");
    fclose(out);
    return 0;
}
