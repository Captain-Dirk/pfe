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

HP 9000/735, HP-UX A.09.05 A, gcc -O2 -fomit-frame-pointer -DUSE_REGS
---------------------------------------------------------------------
RUNNING `BENCHMARK': 1899 Primes   TOOK   720 ms 
RUNNING `SIMPLE':                  TOOK   320 ms 
RUNNING `OUTER':                   TOOK   810 ms 
RUNNING `25 FIB':    75025         TOOK   560 ms 
RUNNING `SEARCHSP':                TOOK   600 ms 

HP 9000/735, HP-UX A.09.05 A, c89 -O
------------------------------------
RUNNING `BENCHMARK': 1899 Primes   TOOK  1370 ms 
RUNNING `SIMPLE':                  TOOK   550 ms 
RUNNING `OUTER':                   TOOK  1510 ms 
RUNNING `25 FIB':    75025         TOOK  1190 ms 
RUNNING `SEARCHSP':                TOOK   560 ms 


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

