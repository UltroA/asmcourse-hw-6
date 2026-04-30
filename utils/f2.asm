global f2

section .text

f2:
    fld qword [esp+4]
    fmul qword [const_2_5]
    fsub qword [const_9_5]
    ret
section .data
    const_2_5 dq 2.5
    const_9_5 dq 9.5

section .note.GNU-stack noexecstack
