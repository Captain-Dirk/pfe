All results with pfe compiled by the C-compiler as noted with the
best applicable optimization.

With gcc this usually means:	-DUSE_REGS -O2 -fomit-frame-pointer
And on some machines:		-DUNROLL_NEXT


IBM PS/2 (16 MHz 386 DX) AIX 1.2, gcc 2.3.3
-------------------------------------------
RUNNING `BENCHMARK': 1899 Primes   TOOK 14399 ms
RUNNING `SIMPLE':                  TOOK  5449 ms
RUNNING `OUTER':                   TOOK 14749 ms
RUNNING `25 FIB':    75025         TOOK 11516 ms
RUNNING `SEARCHSP':                TOOK 32215 ms


HP 9000/43S, HP-UX B.08.00 A, c89 -O
------------------------------------
RUNNING `BENCHMARK': 1899 Primes   TOOK  2340 ms
RUNNING `SIMPLE':                  TOOK  1080 ms
RUNNING `OUTER':                   TOOK  2720 ms
RUNNING `25 FIB':    75025         TOOK  1940 ms
RUNNING `SEARCHSP':                TOOK  3780 ms

HP 9000/43S, HP-UX B.08.00 A, gcc -O2 -fomit-frame-pointer -DUSE_REGS
---------------------------------------------------------------------
RUNNING `BENCHMARK': 1899 Primes   TOOK  1460 ms
RUNNING `SIMPLE':                  TOOK   580 ms
RUNNING `OUTER':                   TOOK  1600 ms
RUNNING `25 FIB':    75025         TOOK  1180 ms
RUNNING `SEARCHSP':                TOOK  3700 ms


Intel 486DX33, FreeBSD-2.0-RELEASE
----------------------------------
RUNNING `BENCHMARK': 1899 Primes   TOOK  1500 ms
RUNNING `SIMPLE':                  TOOK   695 ms
RUNNING `OUTER':                   TOOK  1679 ms
RUNNING `25 FIB':    75025         TOOK  1296 ms
RUNNING `SEARCHSP':                TOOK  3171 ms

Cyrix 486DX2-66, FreeBSD-2.0-RELEASE
------------------------------------
RUNNING `BENCHMARK': 1899 Primes   TOOK  1015 ms
RUNNING `SIMPLE':                  TOOK   468 ms
RUNNING `OUTER':                   TOOK  1148 ms
RUNNING `25 FIB':    75025         TOOK   875 ms
RUNNING `SEARCHSP':                TOOK  1664 ms


IBM RS/6000, AIX 3.2, cc -O3
----------------------------
RUNNING `BENCHMARK': 1899 Primes   TOOK  1480 ms
RUNNING `SIMPLE':                  TOOK   670 ms
RUNNING `OUTER':                   TOOK  1700 ms
RUNNING `25 FIB':    75025         TOOK  1220 ms
RUNNING `SEARCHSP':                TOOK  1440 ms

IBM RS/6000, AIX 3.2, gcc
-------------------------
RUNNING `BENCHMARK': 1899 Primes   TOOK   980 ms
RUNNING `SIMPLE':                  TOOK   470 ms
RUNNING `OUTER':                   TOOK  1130 ms
RUNNING `25 FIB':    75025         TOOK   800 ms
RUNNING `SEARCHSP':                TOOK  1740 ms


AMD 486DX2/80, OS/2 Warp, Watcom C 9.5, options /omaxnet /5r /zp4
-----------------------------------------------------------------
RUNNING `BENCHMARK': 1899 Primes   TOOK  1250 ms
RUNNING `SIMPLE':                  TOOK   470 ms
RUNNING `OUTER':                   TOOK  1290 ms
RUNNING `25 FIB':    75025         TOOK  1000 ms
RUNNING `SEARCHSP':                TOOK  2560 ms

AMD 486DX2/80, OS/2 Warp, gcc
-----------------------------
RUNNING `BENCHMARK': 1899 Primes   TOOK   650 ms
RUNNING `SIMPLE':                  TOOK   310 ms
RUNNING `OUTER':                   TOOK   690 ms
RUNNING `25 FIB':    75025         TOOK   630 ms
RUNNING `SEARCHSP':                TOOK  1250 ms

AMD 486DX2/80, Linux, gcc
-------------------------
RUNNING `BENCHMARK': 1899 Primes   TOOK   630 ms
RUNNING `SIMPLE':                  TOOK   280 ms
RUNNING `OUTER':                   TOOK   690 ms
RUNNING `25 FIB':    75025         TOOK   550 ms
RUNNING `SEARCHSP':                TOOK   880 ms


Intel 486DX4/100, Linux, gcc
----------------------------
RUNNING `BENCHMARK': 1899 Primes   TOOK   500 ms
RUNNING `SIMPLE':                  TOOK   220 ms
RUNNING `OUTER':                   TOOK   550 ms
RUNNING `25 FIB':    75025         TOOK   440 ms
RUNNING `SEARCHSP':                TOOK   830 ms

Intel 486DX4/100, Windows 95, MS Visual C++ 4.2, /Ox /Ot /Ob2 /Gf /Gy
---------------------------------------------------------------------
RUNNING `BENCHMARK': 1899 Primes   TOOK  1650 ms
RUNNING `SIMPLE':                  TOOK   490 ms
RUNNING `OUTER':                   TOOK  1380 ms
RUNNING `25 FIB':    75025         TOOK  1040 ms
RUNNING `SEARCHSP':                TOOK   600 ms


Pentium 66 MHz, NeXTstep, cc -O2 -fomit-frame-pointer
-----------------------------------------------------
RUNNING `BENCHMARK': 1899 Primes   TOOK  1156 ms
RUNNING `SIMPLE':                  TOOK   406 ms
RUNNING `OUTER':                   TOOK  1312 ms
RUNNING `25 FIB':    75025         TOOK   953 ms
RUNNING `SEARCHSP':                TOOK  1875 ms

Pentium 66 MHz, NeXTstep, gcc
-----------------------------
RUNNING `BENCHMARK': 1899 Primes   TOOK   687 ms
RUNNING `SIMPLE':                  TOOK   265 ms
RUNNING `OUTER':                   TOOK   765 ms
RUNNING `25 FIB':    75025         TOOK   593 ms
RUNNING `SEARCHSP':                TOOK  1718 ms


HP 9000/735, HP-UX A.09.05 A, c89 -O
------------------------------------
RUNNING `BENCHMARK': 1899 Primes   TOOK  1370 ms
RUNNING `SIMPLE':                  TOOK   550 ms
RUNNING `OUTER':                   TOOK  1510 ms
RUNNING `25 FIB':    75025         TOOK  1190 ms
RUNNING `SEARCHSP':                TOOK   560 ms

HP 9000/735, HP-UX A.09.05 A, gcc
---------------------------------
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

DECstation 5000/260, gcc
------------------------
RUNNING `BENCHMARK': 1899 Primes   TOOK   464 ms
RUNNING `SIMPLE':                  TOOK   210 ms
RUNNING `OUTER':                   TOOK   484 ms
RUNNING `25 FIB':    75025         TOOK   382 ms
RUNNING `SEARCHSP':                TOOK  1480 ms


DEC 3000, Alpha at 175 MHz, OSF/1 V2.1, cc -O2
----------------------------------------------
RUNNING `BENCHMARK': 1899 Primes   TOOK   716 ms
RUNNING `SIMPLE':                  TOOK   316 ms
RUNNING `OUTER':                   TOOK   799 ms
RUNNING `25 FIB':    75025         TOOK   566 ms
RUNNING `SEARCHSP':                TOOK   616 ms

DEC 3000, Alpha at 175 MHz, OSF/1 V2.1, gcc
-------------------------------------------
RUNNING `BENCHMARK': 1899 Primes   TOOK   349 ms
RUNNING `SIMPLE':                  TOOK   133 ms
RUNNING `OUTER':                   TOOK   383 ms
RUNNING `25 FIB':    75025         TOOK   283 ms
RUNNING `SEARCHSP':                TOOK   716 ms


Cyrix 6x86L PR200 (150 MHz) in Asus TX97E, Linux
------------------------------------------------
RUNNING `BENCHMARK': 1899 Primes   TOOK   360 ms
RUNNING `SIMPLE':                  TOOK   120 ms
RUNNING `OUTER':                   TOOK   410 ms
RUNNING `25 FIB':    75025         TOOK   310 ms
RUNNING `SEARCHSP':                TOOK   350 ms

Cyrix 6x86MX PR300 (233 MHz M2) in Asus TX97E, FreeBSD
------------------------------------------------------
RUNNING `BENCHMARK': 1899 Primes   TOOK   250 ms
RUNNING `SIMPLE':                  TOOK    93 ms
RUNNING `OUTER':                   TOOK   304 ms
RUNNING `25 FIB':    75025         TOOK   242 ms
RUNNING `SEARCHSP':                TOOK   242 ms

AMD K6-2 450, gcc-2.95.3, Linux
-------------------------------
RUNNING `BENCHMARK': 1899 Primes   TOOK    80 ms 
RUNNING `SIMPLE':                  TOOK    40 ms 
RUNNING `OUTER':                   TOOK   100 ms 
RUNNING `25 FIB':    75025         TOOK    70 ms 
RUNNING `SEARCHSP':                TOOK    90 ms ok

AMD Athlon-TB 1333, gcc-2.95.3, FreeBSD
---------------------------------------
RUNNING `BENCHMARK': 1899 Primes   TOOK    46 ms 
RUNNING `SIMPLE':                  TOOK     7 ms 
RUNNING `OUTER':                   TOOK    62 ms 
RUNNING `25 FIB':    75025         TOOK    39 ms 
RUNNING `SEARCHSP':                TOOK    31 ms ok

Intel Pentium-4 1700, gcc-2.95.3, Linux
---------------------------------------
RUNNING `BENCHMARK': 1899 Primes   TOOK    50 ms 
RUNNING `SIMPLE':                  TOOK    10 ms 
RUNNING `OUTER':                   TOOK    90 ms 
RUNNING `25 FIB':    75025         TOOK    60 ms 
RUNNING `SEARCHSP':                TOOK    30 ms ok
