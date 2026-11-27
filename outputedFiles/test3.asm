.section .text
LI t0, 1
LA t1, 0x20000000
SW t0, 0(t1)
LI t2, 2
LA t3, 0x20000004
SW t2, 0(t3)
LI t4, 3
LA t5, 0x20000008
SW t4, 0(t5)
LA t9, 536870916
LW t6,0(t9)
LA t10, 536870920
LW t7,0(t10)
MUL t8, t6, t7
LA t14, 536870912
LW t11,0(t14)
ADD t13, t11, t8
PUTI t13
HALT
HALT
.section .strings
