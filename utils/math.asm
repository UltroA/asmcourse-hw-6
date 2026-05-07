global f1, f2, f3
global fl1, fl2, fl3

section .data
    const_m5: dq -5.0
    const_m3: dq -3.0
    const_0_5 dq 0.5
    const_1 dq 1.0
    const_2 dq 2.0
    const_2_5 dq 2.5
    const_3 dq 3.0
    const_5: dq 5.0
    const_9_5 dq 9.5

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

fl1:
    fld qword [esp+4]
    fadd qword [const_1]
    fld st0
    fmul st0, st1
    fstp st1
    fmul qword [const_2]
    fld qword [const_m3]
    fdivrp st1, st0
    ret

fl2:
    fld qword [const_2_5]
    ret

fl3:
    fld qword [esp+4]
    fld st0
    fmul st0, st1
    fstp st1
    fld qword [const_m5]
    fdivrp st1, st0
    ret

section .note.GNU-stack noexecstack
