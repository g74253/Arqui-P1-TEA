    .section .init
    .globl _start
_start:
    la sp, _stack_top   # inicializar stack
    call main           # saltar a main
1:  j 1b                # loop infinito al terminar

