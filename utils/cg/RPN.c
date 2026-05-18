#include "RPN.h"

static Node *makeNum(double v) {
    Node *n = calloc(1, sizeof(Node));
    n->type = NODE_NUM;
    n->value = v;
    return n;
}

static Node *makeVar(void) {
    Node *n = calloc(1, sizeof(Node));
    n->type = NODE_VAR;
    return n;
}

static Node *makeBinop(const char *op, Node *l, Node *r) {
    Node *n = calloc(1, sizeof(Node));
    n->type = NODE_BINOP;
    strcpy(n->op, op);
    n->left = l;
    n->right = r;
    return n;
}

static Node *makeFunc(const char *fn, Node *arg) {
    Node *n = calloc(1, sizeof(Node));
    n->type = NODE_FUNC;
    strcpy(n->op, fn);
    n->arg = arg;
    return n;
}

static Node *copyNode(Node *n) {
    if (!n) return NULL;
    Node *c = malloc(sizeof(Node));
    *c = *n;
    c->left = copyNode(n->left);
    c->right = copyNode(n->right);
    c->arg = copyNode(n->arg);
    return c;
}

void freeNode(Node *n) {
    if (!n) return;
    freeNode(n->left);
    freeNode(n->right);
    freeNode(n->arg);
    free(n);
}

static int isNum(Node *n, double v) {
    return n && n->type == NODE_NUM && n->value == v;
}

static int isConstNode(Node *n) {
    return n && n->type == NODE_NUM;
}

static double applyOp(const char *op, double a, double b) {
    if (!strcmp(op, "+")) return a + b;
    if (!strcmp(op, "-")) return a - b;
    if (!strcmp(op, "*")) return a * b;
    if (!strcmp(op, "/")) return a / b;
    return 0.0;
}

Node *simplify(Node *n) {
    if (!n) return n;

    if (n->type == NODE_BINOP) {
        n->left  = simplify(n->left);
        n->right = simplify(n->right);
    } else if (n->type == NODE_FUNC) {
        n->arg = simplify(n->arg);
    }

    if (n->type != NODE_BINOP) return n;

    Node *L = n->left;
    Node *R = n->right;
    const char *op = n->op;

    if (isConstNode(L) && isConstNode(R)) {
        double val = applyOp(op, L->value, R->value);
        freeNode(n);
        return makeNum(val);
    }

    if (!strcmp(op, "+")) {
        if (isNum(L, 0.0)) {
            Node *r = R; n->right = NULL; freeNode(n); return r;
        }
        if (isNum(R, 0.0)) {
            Node *l = L; n->left = NULL; freeNode(n); return l;
        }

        if (isConstNode(R) && L->type == NODE_BINOP && !strcmp(L->op, "+")) {
            if (isConstNode(L->right)) {
                double merged = L->right->value + R->value;
                Node *a = L->left; L->left = NULL;
                freeNode(n->right);
                freeNode(L->right);
                freeNode(L);
                Node *result = makeBinop("+", a, makeNum(merged));
                return simplify(result);
            }
            if (isConstNode(L->left)) {
                double merged = L->left->value + R->value;
                Node *a = L->right; L->right = NULL;
                freeNode(n->right);
                freeNode(L->left);
                freeNode(L);
                Node *result = makeBinop("+", a, makeNum(merged));
                return simplify(result);
            }
        }
    }

    if (!strcmp(op, "-")) {
        if (isNum(R, 0.0)) {
            Node *l = L; n->left = NULL; freeNode(n); return l;
        }
    }

    if (!strcmp(op, "*")) {
        if (isNum(L, 0.0)) {
            freeNode(n); return makeNum(0.0);
        }
        if (isNum(R, 0.0)) {
            freeNode(n); return makeNum(0.0);
        }
        if (isNum(L, 1.0)) {
            Node *r = R; n->right = NULL; freeNode(n); return r;
        }
        if (isNum(R, 1.0)) {
            Node *l = L; n->left = NULL; freeNode(n); return l;
        }
        if (isNum(L, -1.0)) {
            Node *r = R; n->right = NULL; freeNode(n);
            return makeBinop("-", makeNum(0.0), r);
        }
        if (isNum(R, -1.0)) {
            Node *l = L; n->left = NULL; freeNode(n);
            return makeBinop("-", makeNum(0.0), l);
        }

        if (isConstNode(R) && L->type == NODE_BINOP && !strcmp(L->op, "*")) {
            if (isConstNode(L->right)) {
                double merged = L->right->value * R->value;
                Node *a = L->left; L->left = NULL;
                freeNode(n->right);
                freeNode(L->right);
                freeNode(L);
                Node *result = makeBinop("*", a, makeNum(merged));
                return simplify(result);
            }
            if (isConstNode(L->left)) {
                double merged = L->left->value * R->value;
                Node *a = L->right; L->right = NULL;
                freeNode(n->right);
                freeNode(L->left);
                freeNode(L);
                Node *result = makeBinop("*", a, makeNum(merged));
                return simplify(result);
            }
        }
    }

    if (!strcmp(op, "/")) {
        if (isNum(R, 1.0)) {
            Node *l = L; n->left = NULL; freeNode(n); return l;
        }
    }

    return n;
}

Node *diff(Node *n) {
    switch (n->type) {
        case NODE_NUM: return makeNum(0.0);
        case NODE_VAR: return makeNum(1.0);

        case NODE_BINOP: {
            Node *fl = diff(n->left);
            Node *fr = diff(n->right);
            if (!strcmp(n->op, "+")) return makeBinop("+", fl, fr);
            if (!strcmp(n->op, "-")) return makeBinop("-", fl, fr);
            if (!strcmp(n->op, "*"))
                return makeBinop("+",
                                 makeBinop("*", fl, copyNode(n->right)),
                                 makeBinop("*", copyNode(n->left), fr));
            if (!strcmp(n->op, "/")) {
                Node *num = makeBinop("-",
                                      makeBinop("*", fl, copyNode(n->right)),
                                      makeBinop("*", copyNode(n->left), fr));
                Node *den = makeBinop("*", copyNode(n->right), copyNode(n->right));
                return makeBinop("/", num, den);
            }
            break;
        }

        case NODE_FUNC: {
            Node *fp = diff(n->arg);
            if (!strcmp(n->op, "sin"))
                return makeBinop("*", makeFunc("cos", copyNode(n->arg)), fp);
            if (!strcmp(n->op, "cos"))
                return makeBinop("*",
                                 makeBinop("*", makeNum(-1.0), makeFunc("sin", copyNode(n->arg))),
                                 fp);
            if (!strcmp(n->op, "tan"))
                return makeBinop("/", fp,
                                 makeBinop("*",
                                           makeFunc("cos", copyNode(n->arg)),
                                           makeFunc("cos", copyNode(n->arg))));
            if (!strcmp(n->op, "cot"))
                return makeBinop("/",
                                 makeBinop("*", makeNum(-1.0), fp),
                                 makeBinop("*",
                                           makeFunc("sin", copyNode(n->arg)),
                                           makeFunc("sin", copyNode(n->arg))));
            if (!strcmp(n->op, "sqrt"))
                return makeBinop("/", fp,
                                 makeBinop("*", makeNum(2.0), makeFunc("sqrt", copyNode(n->arg))));
            if (!strcmp(n->op, "log"))
                return makeBinop("/", fp, copyNode(n->arg));
            if (!strcmp(n->op, "exp"))
                return makeBinop("*", makeFunc("exp", copyNode(n->arg)), fp);
            break;
        }
    }
    return makeNum(0.0);
}

Node *parseRPN(const char *line) {
    Node *stack[256];
    int depth = 0;
    char buf[256];
    strncpy(buf, line, 255);
    buf[255] = '\0';

    double v;
    char *token = strtok(buf, " \n");
    while (token) {
        if (sscanf(token, "%lf", &v) == 1) {
            stack[depth++] = makeNum(v);
        } else if (!strcmp(token, "pi")) {
            stack[depth++] = makeNum(PI);
        } else if (strlen(token) == 1 && isalpha(token[0])) {
            stack[depth++] = makeVar();
        } else if (isoperand(token)) {
            Node *b = stack[--depth];
            Node *a = stack[--depth];
            stack[depth++] = makeBinop(token, a, b);
        } else if (isFunc(token)) {
            Node *a = stack[--depth];
            stack[depth++] = makeFunc(token, a);
        }
        token = strtok(NULL, " \n");
    }
    return depth > 0 ? stack[0] : makeNum(0.0);
}

void treeToRPN(Node *n, char *buf, int *pos, int bufsize) {
    if (*pos >= bufsize - 32) return;
    switch (n->type) {
        case NODE_NUM: *pos += sprintf(buf + *pos, "%.10g ", n->value);
            break;
        case NODE_VAR: *pos += sprintf(buf + *pos, "x ");
            break;
        case NODE_BINOP:
            treeToRPN(n->left, buf, pos, bufsize);
            treeToRPN(n->right, buf, pos, bufsize);
            *pos += sprintf(buf + *pos, "%s ", n->op);
            break;
        case NODE_FUNC:
            treeToRPN(n->arg, buf, pos, bufsize);
            *pos += sprintf(buf + *pos, "%s ", n->op);
            break;
    }
}
