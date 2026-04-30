global f1

section .text

f1:
    fld     qword [esp+4]
    fadd    qword [const_1]

    fld     qword [const_0_5]
    fdivrp  st1, st0

    fadd    qword [const_1]
    fmul    qword [const_3]

    ret

section .data
const_0_5 dq 0.5
const_1   dq 1.0
const_3   dq 3.0

section .note.GNU-stack noexecstack
