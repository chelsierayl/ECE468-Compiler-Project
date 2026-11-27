.section .text
LI t0, 0
LA t1, 0x20000000
SW t0, 0(t1)
LA t5, 536870912
LW t2,0(t5)
LI t3, 4
ADD t4, t2, t3
LA t7, 0x20000000
SW t4, 0(t7)
LA t9, 536870912
LW t8,0(t9)
PUTI t8
HALT
HALT
.section .strings
