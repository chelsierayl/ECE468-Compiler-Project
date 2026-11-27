.section .text
LI t0, 10
LA t1, 0x20000000
SW t0, 0(t1)
LI t2, 5
LA t3, 0x20000004
SW t2, 0(t3)
LA t7, 536870912
LW t4,0(t7)
LA t8, 536870916
LW t5,0(t8)
DIV t6, t4, t5
PUTI t6
LA t10, 0x10000000
PUTS t10
HALT
HALT
.section .strings
0x10000000 "Hello world\n"
