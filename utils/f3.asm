global f3

section .text
f3:
    fld qword [esp + 4]
    fdivr qword [const5]
    ret

section .data
    const5: dq 5.0


section .note.GNU-stack noexecstack
