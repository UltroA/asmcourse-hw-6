global f1

section .text

f1:
    fld     qword [esp+4]      ; ST0 = x
    fadd    qword [const_1]    ; ST0 = x + 1

    fld     qword [const_0_5]  ; ST0 = 0.5, ST1 = x+1
    fdivrp  st1, st0           ; ST0 = 0.5 / (x+1)

    fadd    qword [const_1]    ; ST0 = (0.5/(x+1)) + 1
    fmul    qword [const_3]    ; ST0 = 3 * (...)

    ret

section .data
const_0_5 dq 0.5
const_1   dq 1.0
const_3   dq 3.0