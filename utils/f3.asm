global f3

section .text
f3:
    fld qword [const5]
    fdiv qword [esp + 4]

    ret

section .data
    const5: dq 5.0