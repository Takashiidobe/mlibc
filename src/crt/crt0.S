    .section .text
    .globl _start
    .type _start, @function
_start:
    move.l  (%sp), %d0          /* argc */
    lea     4(%sp), %a0         /* argv */
    move.l  %a0, %a1
1:
    move.l  (%a1)+, %d1
    bne     1b                  /* skip argv entries */
    move.l  %a1, %a2            /* envp */

    move.l  %a2, -(%sp)
    move.l  %a0, -(%sp)
    move.l  %d0, -(%sp)
    jsr     __mlibc_start_main
    lea     12(%sp), %sp

    move.l  %d0, -(%sp)
    jsr     __mlibc_exit
    lea     4(%sp), %sp

    bra     .                   /* should never return */
    .size _start, . - _start

    .section .note.GNU-stack,"",@progbits
