#include "gen.h"

// Констра для объявления .data
constStruct constTable[256];
int constCount = 0;
FILE *out = NULL;


// слот по своей сути "мониторит" есть ли нужная переменная на стеке прямо сейчас или нет
typedef enum { SLOT_NUM, SLOT_VAR, SLOT_RESULT } SlotKind;

typedef struct {
    SlotKind kind;
    double value;
} slot;

static slot asmStack[256];
int asmDepth = 0;

static void makeLabel(double v, char *res) {
    if (v == PI) {
        strcpy(res, "const_pi");
        return;
    }

    char buf[64];
    sprintf(buf, "%.10g", v);

    char *p = buf;
    int i = 0;
    if (*p == '-') {
        res[i++] = 'm';
        p++;
    }
    while (*p) {
        switch (*p++) {
            case '.': res[i++] = '_';
                break;
            case '-': res[i++] = 'm';
                break;
            default: res[i++] = p[-1];
                break;
        }
    }
    res[i] = '\0';

    char tmp[64];
    strcpy(tmp, res);
    sprintf(res, "const_%s", tmp);
}

static const char *getConst(double v) {
    for (int i = 0; i < constCount; i++)
        if (constTable[i].value == v) return constTable[i].label;

    makeLabel(v, constTable[constCount].label);
    constTable[constCount].value = v;
    return constTable[constCount++].label;
}

void collectConsts(char *line) {
    char *token = strtok(line, " \n");
    double tempD;

    while (token != NULL) {
        if (sscanf(token, "%lf", &tempD) == 1)
            getConst(tempD);
        else if (!strcmp(token, "pi"))
            getConst(PI);
        token = strtok(NULL, " \n");
    }
}

static void load2stack(slot s) {
    if (s.kind == SLOT_VAR)
        fprintf(out, "\tfld qword [ebp+8]\n");
    else
        fprintf(out, "\tfld qword [%s]\n", getConst(s.value));
}

static void pushSlot(slot s) {
    asmStack[asmDepth++] = s;
}

static slot popSlot(void) {
    return asmStack[--asmDepth];
}

static void pushResult(void) {
    slot s;
    s.kind = SLOT_RESULT;
    s.value = 0;
    pushSlot(s);
}

static void genOperator(const char *op) {
    slot b = popSlot();
    slot a = popSlot();


    if (a.kind != SLOT_RESULT) load2stack(a);
    if (b.kind != SLOT_RESULT) load2stack(b);

    /* Теперь st1 = a, st0 = b */
    if (!strcmp(op, "+")) fprintf(out, "\tfaddp st1, st0\n");
    else if (!strcmp(op, "-")) fprintf(out, "\tfsubp st1, st0\n");
    else if (!strcmp(op, "*")) fprintf(out, "\tfmulp st1, st0\n");
    else if (!strcmp(op, "/")) fprintf(out, "\tfdivp st1, st0\n");

    pushResult();
}

static void genFunc(const char *fn) {
    slot a = popSlot();
    if (a.kind != SLOT_RESULT) load2stack(a);

    if (!strcmp(fn, "sin")) fprintf(out, "\tfsin\n");
    else if (!strcmp(fn, "cos")) fprintf(out, "\tfcos\n");
    else if (!strcmp(fn, "sqrt")) fprintf(out, "\tfsqrt\n");
    else if (!strcmp(fn, "tan")) {
        fprintf(out, "\tfptan\n");
        fprintf(out, "\tfstp st0\n");
    } else if (!strcmp(fn, "cot")) {
        fprintf(out, "\tfptan\n");
        fprintf(out, "\tfdivrp st1, st0\n");
    } else if (!strcmp(fn, "log")) {
        fprintf(out, "\tfldln2\n");
        fprintf(out, "\tfxch st1\n");
        fprintf(out, "\tfyl2x\n");
    } else if (!strcmp(fn, "exp")) {
        fprintf(out, "\tfldl2e\n");
        fprintf(out, "\tfmulp st1, st0\n");
        fprintf(out, "\tfld st0\n");
        fprintf(out, "\tfrndint\n");
        fprintf(out, "\tfsub st1, st0\n");
        fprintf(out, "\tfxch st1\n");
        fprintf(out, "\tf2xm1\n");
        fprintf(out, "\tfld1\n");
        fprintf(out, "\tfaddp st1, st0\n");
        fprintf(out, "\tfscale\n");
        fprintf(out, "\tfstp st1\n");
    }

    pushResult();
}

int isoperand(const char *c) {
    return (!strcmp(c, "+") ||
            !strcmp(c, "-") ||
            !strcmp(c, "*") ||
            !strcmp(c, "/"));
}

int isFunc(const char *c) {
    return (!strcmp(c, "sin") || !strcmp(c, "cos") ||
            !strcmp(c, "tan") || !strcmp(c, "cot") ||
            !strcmp(c, "sqrt") || !strcmp(c, "log") ||
            !strcmp(c, "exp"));
}

int genRPN(char *line) {
    asmDepth = 0;

    char *token = strtok(line, " \n");
    if (token == NULL) return 0;

    double tempD;

    while (token != NULL) {
        // double
        if (sscanf(token, "%lf", &tempD) == 1) {
            getConst(tempD);
            slot s;
            s.kind = SLOT_NUM;
            s.value = tempD;
            pushSlot(s);
        }
        // pi
        else if (!strcmp(token, "pi")) {
            getConst(PI);
            slot s;
            s.kind = SLOT_NUM;
            s.value = PI;
            pushSlot(s);
        }
        // x
        else if (strlen(token) == 1 && isalpha(token[0])) {
            slot s;
            s.kind = SLOT_VAR;
            s.value = 0;
            pushSlot(s);
        } else if (isoperand(token)) {
            genOperator(token);
        } else if (isFunc(token)) {
            genFunc(token);
        }

        token = strtok(NULL, " \n");
    }
    if (asmDepth == 1 && asmStack[0].kind != SLOT_RESULT)
        load2stack(asmStack[0]);

    return 1;
}
