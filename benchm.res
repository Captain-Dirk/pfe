IBM PS/2 (16 MHz 386 DX) AIX 1.2, gcc -O2 -fomit-frame-pointer -DUSE_REGS
-------------------------------------------------------------------------
RUNNING `BENCHMARK': 1899 Primes   TOOK 15982 ms
RUNNING `SIMPLE':                  TOOK  6683 ms
RUNNING `OUTER':                   TOOK 17199 ms
RUNNING `25 FIB':    75025         TOOK 12832 ms
RUNNING `SEARCHSP':                TOOK 17515 ms


IBM RS/6000, AIX 3.2, cc -O3
----------------------------
RUNNING `BENCHMARK': 1899 Primes   TOOK  1480 ms 
RUNNING `SIMPLE':                  TOOK   670 ms 
RUNNING `OUTER':                   TOOK  1700 ms 
RUNNING `25 FIB':    75025         TOOK  1220 ms 
RUNNING `SEARCHSP':                TOOK  1440 ms 

IBM RS/6000, AIX 3.2, gcc -O2 -fomit-frame-pointer -DUSE_REGS
-------------------------------------------------------------
RUNNING `BENCHMARK': 1899 Primes   TOOK  1020 ms 
RUNNING `SIMPLE':                  TOOK   510 ms 
RUNNING `OUTER':                   TOOK  1200 ms 
RUNNING `25 FIB':    75025         TOOK   830 ms 
RUNNING `SEARCHSP':                TOOK  1400 ms 


AMD 486DX2/80, OS/2 Warp, Watcom C 9.5, options /omaxnet /5r /zp4
-----------------------------------------------------------------
RUNNING `BENCHMARK': 1899 Primes   TOOK  1250 ms
RUNNING `SIMPLE':                  TOOK   470 ms
RUNNING `OUTER':                   TOOK  1290 ms
RUNNING `25 FIB':    75025         TOOK  1000 ms
RUNNING `SEARCHSP':                TOOK  2560 ms

AMD 486DX2/80, OS/2 Warp, gcc -O2 -fomit-frame-pointer
------------------------------------------------------
RUNNING `BENCHMARK': 1899 Primes   TOOK  2130 ms
RUNNING `SIMPLE':                  TOOK   470 ms
RUNNING `OUTER':                   TOOK  1340 ms
RUNNING `25 FIB':    75025         TOOK   970 ms
RUNNING `SEARCHSP':                TOOK  2970 ms

AMD 486DX2/80, OS/2 Warp, gcc -O2 -fomit-frame-pointer -DUSE_REGS
-----------------------------------------------------------------
RUNNING `BENCHMARK': 1899 Primes   TOOK   720 ms
RUNNING `SIMPLE':                  TOOK   340 ms
RUNNING `OUTER':                   TOOK   820 ms
RUNNING `25 FIB':    75025         TOOK   680 ms
RUNNING `SEARCHSP':                TOOK  2960 ms

AMD 486DX2/80, Linux, gcc -O2 -fomit-frame-pointer -DUSE_REGS
-------------------------------------------------------------
RUNNING `BENCHMARK': 1899 Primes   TOOK   710 ms 
RUNNING `SIMPLE':                  TOOK   340 ms 
RUNNING `OUTER':                   TOOK   800 ms 
RUNNING `25 FIB':    75025         TOOK   620 ms 
RUNNING `SEARCHSP':                TOOK   860 ms 


Pentium 66 MHz, NeXTstep, cc -O2 -fomit-frame-pointer
-----------------------------------------------------
RUNNING `BENCHMARK': 1899 Primes   TOOK  1156 ms 
RUNNING `SIMPLE':                  TOOK   406 ms 
RUNNING `OUTER':                   TOOK  1312 ms 
RUNNING `25 FIB':    75025         TOOK   953 ms 
RUNNING `SEARCHSP':                TOOK  1875 ms 

Pentium 66 MHz, NeXTstep, gcc -O2 -fomit-frame-pointer -DUSE_REGS
-----------------------------------------------------------------
RUNNING `BENCHMARK': 1899 Primes   TOOK   687 ms 
RUNNING `SIMPLE':                  TOOK   265 ms 
RUNNING `OUTER':                   TOOK   765 ms 
RUNNING `25 FIB':    75025         TOOK   593 ms 
RUNNING `SEARCHSP':                TOOK  1718 ms 


HP 9000/43S, HP-UX B.08.00 A, c89 -O
------------------------------------
RUNNING `BENCHMARK': 1899 Primes   TOOK  2340 ms 
RUNNING `SIMPLE':                  TOOK  1080 ms 
RUNNING `OUTER':                   TOOK  2720 ms 
RUNNING `25 FIB':    75025         TOOK  1940 ms 
RUNNING `SEARCHSP':                TOOK  3780 ms 

HP 9000/43S, HP-UX B.08.00 A, gcc -O2 -fomit-frame-pointer
----------------------------------------------------------
RUNNING `BENCHMARK': 1899 Primes   TOOK  2160 ms 
RUNNING `SIMPLE':                  TOOK   880 ms 
RUNNING `OUTER':                   TOOK  2380 ms 
RUNNING `25 FIB':    75025         TOOK  1760 ms 
RUNNING `SEARCHSP':                TOOK  3820 ms 

HP 9000/43S, HP-UX B.08.00 A, gcc -O2 -fomit-frame-pointer -DUSE_REGS
---------------------------------------------------------------------
RUNNING `BENCHMARK': 1899 Primes   TOOK  1560 ms 
RUNNING `SIMPLE':                  TOOK   580 ms 
RUNNING `OUTER':                   TOOK  1680 ms 
RUNNING `25 FIB':    75025         TOOK  1300 ms 
RUNNING `SEARCHSP':                TOOK  3740 ms 


HP 9000/735, HP-UX A.09.05 A, c89 -O
------------------------------------
RUNNING `BENCHMARK': 1899 Primes   TOOK  1370 ms 
RUNNING `SIMPLE':                  TOOK   550 ms 
RUNNING `OUTER':                   TOOK  1510 ms 
RUNNING `25 FIB':    75025         TOOK  1190 ms 
RUNNING `SEARCHSP':                TOOK   560 ms 

HP 9000/735, HP-UX A.09.05 A, gcc -O2 -fomit-frame-pointer -DUSE_REGS
---------------------------------------------------------------------
RUNNING `BENCHMARK': 1899 Primes   TOOK   720 ms 
RUNNING `SIMPLE':                  TOOK   320 ms 
RUNNING `OUTER':                   TOOK   810 ms 
RUNNING `25 FIB':    75025         TOOK   560 ms 
RUNNING `SEARCHSP':                TOOK   600 ms 


DECstation 5000/260, cc -O2
---------------------------
RUNNING `BENCHMARK': 1899 Primes   TOOK   703 ms
RUNNING `SIMPLE':                  TOOK   394 ms
RUNNING `OUTER':                   TOOK   925 ms
RUNNING `25 FIB':    75025         TOOK   578 ms
RUNNING `SEARCHSP':                TOOK   624 ms

DECstation 5000/260, gcc -O2 -fomit-frame-pointer -DUSE_REGS
------------------------------------------------------------
RUNNING `BENCHMARK': 1899 Primes   TOOK   488 ms
RUNNING `SIMPLE':                  TOOK   238 ms
RUNNING `OUTER':                   TOOK   562 ms
RUNNING `25 FIB':    75025         TOOK   398 ms
RUNNING `SEARCHSP':                TOOK   632 ms


DEC 3000, Alpha at 175 MHz, OSF/1 V2.1, cc -O2
----------------------------------------------
RUNNING `BENCHMARK': 1899 Primes   TOOK   716 ms 
RUNNING `SIMPLE':                  TOOK   316 ms 
RUNNING `OUTER':                   TOOK   799 ms 
RUNNING `25 FIB':    75025         TOOK   566 ms 
RUNNING `SEARCHSP':                TOOK   616 ms

DEC 3000, Alpha at 175 MHz, OSF/1 V2.1, gcc -O2 -fomit-frame-pointer -DUSE_REGS
-------------------------------------------------------------------------------
RUNNING `BENCHMARK': 1899 Primes   TOOK   349 ms 
RUNNING `SIMPLE':                  TOOK   133 ms 
RUNNING `OUTER':                   TOOK   383 ms 
RUNNING `25 FIB':    75025         TOOK   283 ms 
RUNNING `SEARCHSP':                TOOK   716 ms 
