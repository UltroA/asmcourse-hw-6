global f1, f2, f3
global fl1, fl2, fl3

section .data
    const_m5: dq -5.0
    const_m3: dq -3.0
    const_m1_5: dq -1.5
    const_0_5: dq 0.5
    const_1: dq 1.0
    const_2: dq 2.0
    const_2_5: dq 2.5
    const_3: dq 3.0
    const_5: dq 5.0
    const_9_5: dq 9.5

section .text
f1:
    push ebp
	mov ebp, esp
    fld qword [const_0_5]
    fld qword [esp + 8]
    fadd qword [const_1]
    fdivp st1, st0
    fadd qword [const_1]
    fmul qword [const_3]
    pop ebp
	ret
f2:
    push ebp
	mov ebp, esp
    fld qword [esp + 8]
    fmul qword [const_2_5]
    fsub qword [const_9_5]
    pop ebp
    ret

f3:
    push ebp
	mov ebp, esp
    fld qword [esp + 8]
    fdivr qword [const_5]
    pop ebp
    ret

fl1:
    push ebp
	mov ebp, esp
    fld qword [const_m1_5]
    fld qword [esp + 8]
    fadd qword [const_1]
    fld st0
    fmulp st1, st0
    fdivp st1, st0
    pop ebp
    ret

fl2:
    push ebp
	mov ebp, esp
    fld qword [const_2_5]
    pop ebp
    ret

fl3:
    push ebp
	mov ebp, esp
    fld qword [const_m5]
    fld qword [esp + 8]
    fld st0
    fmulp st1, st0
    fdivp st1, st0
    pop ebp
    ret

section .note.GNU-stack noalloc noexec nowrite progbits
