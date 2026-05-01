global f1, f2, f3

section .data
    const_0_5 dq 0.5
    const_1 dq 1.0
    const_3 dq 3.0
    const_2_5 dq 2.5
    const_9_5 dq 9.5
    const_5: dq 5.0

section .text
f1:
    fld qword [esp+4]
    fadd qword [const_1]

    fld qword [const_0_5]
    fdivrp st1, st0

    fadd qword [const_1]
    fmul qword [const_3]

    ret

f2:
    fld qword [esp+4]
    fmul qword [const_2_5]
    fsub qword [const_9_5]
    ret

f3:
    fld qword [esp + 4]
    fdivr qword [const_5]
    ret



section .note.GNU-stack noexecstack
