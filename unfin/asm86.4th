\
\ asm86.4th ---	Forth-style assembler for vanilla 8086
\
\ (duz 23May94)	Modified from an 8086-assembler for a Forth-83 system
\		created by Dirk Zoller, November 1987.
\

ONLY
EXTENSIONS ALSO
FORTH ALSO DEFINITIONS

[IFDEF] ASSEMBLER  FORGET ASSEMBLER  [THEN]
VOCABULARY ASSEMBLER IMMEDIATE
ASSEMBLER ALSO DEFINITIONS

HEX

\ access target memory

: T!		\ n addr --- ; store 2 bytes, low byte first
		2DUP C!  SWAP 8 RSHIFT SWAP C! ;

: T,		\ n --- ; compile to dictionary
		DUP C,  8 RSHIFT C, ;

\ operand specification

: ?op		\ flag ---
		ABORT" illegal operand" ;

VARIABLE disp	\ displacement

: disp,		\ op --- ; assemble displacement
		DUP 0FF AND 6 =
		IF  DROP  disp @ T,
		ELSE
		    CASE  0C0 AND
			40 OF  disp @ C,  ENDOF
			80 OF  disp @ T,  ENDOF
		    ENDCASE
		THEN ;

: B		\ op --- op' ; force byte memory operand
		0FEFF AND ;

-4 CONSTANT #   \ denote immediate operand

\ addressing modes

100 CONSTANT [BX+SI]	0C0 CONSTANT AL		1C0 CONSTANT AX
101 CONSTANT [BX+DI]	0C1 CONSTANT CL		1C1 CONSTANT CX
102 CONSTANT [BP+SI]	0C2 CONSTANT DL		1C2 CONSTANT DX
103 CONSTANT [BP+DI]	0C3 CONSTANT BL		1C3 CONSTANT BX
104 CONSTANT [SI]	0C4 CONSTANT AH		1C4 CONSTANT SP
105 CONSTANT [DI]	0C5 CONSTANT CH		1C5 CONSTANT BP
			0C6 CONSTANT DH		1C6 CONSTANT SI
107 CONSTANT [BX]	0C7 CONSTANT BH		1C7 CONSTANT DI

: ]W	( n --- op )	disp ! 106 ;
: ]B	( n --- op )	disp ! 6 ;

8000 CONSTANT ES	8080 CONSTANT CS
8010 CONSTANT SS	8018 CONSTANT DS

: r/m		CONSTANT DOES> @
		    OVER disp !
		    OVER -80 < ROT 7F > OR IF  40 +  THEN ;

140 r/m +BX+SI]		141 r/m +BX+DI]
142 r/m +BP+SI]		143 r/m +BP+DI]
144 r/m +SI]		145 r/m +DI]
146 r/m +BP]		147 r/m +BX]

: [BP]		0 +BP] ;

\ simple opcodes and prefixes

: inh1		CONSTANT  DOES> @ C, ;

26 inh1 ES:	27 inh1 DAA,	2E inh1 CS:	2F inh1 DAS,
36 inh1 SS:	37 inh1 AAA,	3E inh1 DS:	3F inh1 AAS,

90 inh1 NOP,
98 inh1 CBW,	99 inh1 CWD,
9B inh1 WAIT,
9C inh1 PUSHF,	9D inh1 POPF,
9E inh1 SAHF,	9F inh1 LAHF,

0A4 inh1 MOVSB,	0A5 inh1 MOVSW,	0A6 inh1 CMPSB,	0A7 inh1 CMPSW,
0AA inh1 STOSB,	0AB inh1 STOSW,	0AC inh1 LODSB,	0AD inh1 LODSW,
0AE inh1 SCASB,	0AF inh1 SCASW,

0CC inh1 INT3,	0CE inh1 INTO,	0CF inh1 IRET,

0D7 inh1 XLAT,

0F0 inh1 LOCK,
0F2 inh1 REPNZ	0F3 inh1 REPZ	0F2 inh1 REP
0F2 inh1 REPNE	0F3 inh1 REPE
0F4 inh1 HLT,	0F5 inh1 CMC,	0F8 inh1 CLC,	0F9 inh1 STC,
0FA inh1 CLI,	0FB inh1 STI,	0FC inh1 CLD,	0FD inh1 STD,

\ one operand arithmetic and logic

: op1,		\ operand opcode ---
		OVER OR FLIP T, disp, ;

: 1op1		CONSTANT    ( opc --- )
		DOES>	( operand --- )  @ op1, ;

0F610 1op1 NOT,	 0F618 1op1 NEG,
0F620 1op1 MUL,	 0F628 1op1 IMUL,
0F630 1op1 DIV,	 0F638 1op1 IDIV,

: AAM,		0AD4 , ;
: AAD,		0AD5 , ;

: ?x		\ op --- flag ; is operand a 16 bit register?
		AX AND AX = ;

: op2,		\ op pfa flag ---
		IF  CELL+ C@  SWAP 7 AND OR  C,
		ELSE  @ op1,  THEN ;

: 1op2		CONSTANT ( opc1 opc2 --- )  C,
		DOES>	   ( operand --- )  OVER ?x op2, ;

40 0FE00 1op2 INC,
48 0FE08 1op2 DEC,

: 1op3		CONSTANT
		DOES>   ( op mode --- ; mode: CL or 1 )
		@  SWAP 1- IF  200 OR  THEN  op1, ;

0D000 1op3 ROL,	 0D008 1op3 ROR,
0D010 1op3 RCL,	 0D018 1op3 RCR,
0D020 1op3 SHL,	 0D028 1op3 SHR,
0D020 1op3 SAL,	 0D038 1op3 SAR,

\ PUSH and POP

: ?s		\ op --- flag ; is it segment register?
		F000 AND 8000 = ;

: ?word		\ op --- ; abort if not word
		100 AND 0= ABORT" word only" ;

: 1op4		CONSTANT ( opc1 opc2 opc3 --- )  C, C,
		DOES>	( op --- )
		OVER ?s IF  CELL+ 1+ C@ OR C,
		ELSE  OVER ?word  OVER ?x op2,  THEN ;

7 58 8F00 1op4 POP,
6 50 FF00 1op4 PUSH,

\ IN, OUT and INT

: 1op5	  CONSTANT
		DOES>   ( op1 op2 --- )
		@ SWAP FLIP OR  OVER DX =
		IF  8 OR C,  DROP  ELSE  C, C,  THEN ;

0E4 1op5 IN,	0E6 1op5 OUT,

: INT,	  ( n --- )   0CD C, C, ;

\ two operand arithmetic and logic

: ?a	( op --- flag ; true if AX or AL )
		0FF AND AL = ;
: ?m	( op --- flag ; true if direct address operand )
		0FF AND 6 = ;
: ?r	( op --- flag ; true if register )
		AL AND AL = ;
: ?w	( op --- flag ; true if word operand )
		[BX+SI] AND [BX+SI] = ;

: ?reg	  ( op --- )
		?r NOT ABORT" needs register operand" ;

\ two operand arithmetic and logic

: op3,	  ( dest src opc --- )
		>R  OVER ?r
		IF  SWAP  ELSE  DUP ?reg  R> -3 AND >R  THEN
		7 AND 3 SHIFT  R> FLIP OR  op1, ;

: #1,	   ( n op --- ; assemble immediate word or byte )
		?w IF  ,  ELSE  C,  THEN ;

: #2,	   ( dest n opc flag --- )
		ROT  DUP>R
		0FF00 AND 0= AND  2 PICK ?w AND  DUP>R
		IF  200 OR  THEN
		OVER SWAP op1,
		?w NOT R> OR  IF  R> C,  ELSE  R> ,  THEN ;

\ load address and exchange

: 2op1	  CONSTANT DOES> >R OVER ?reg R> @ op3, ;

08F 2op1 LEA,   0C6 2op1 LES,   0C7 2op1 LDS,

: XCHG,	 ( op1 op2 --- )
		DUP AX = IF  SWAP  THEN
		OVER AX = IF  DUP ?x
		IF  7 AND  90 OR  C,  DROP EXIT  THEN  THEN
		OVER ?r IF  SWAP  THEN  86 op3, ;

\ two operand arithmetic and logic

: 2op2	  CONSTANT	( flag opc1 opc2 opc3  --- ) C, C, ,
		DOES>	   ( dest src --- )
		>R  DUP # =
		IF  DROP  OVER ?a
			IF  DUP FLIP  R> 2+ C@  OR C,  #1,
			ELSE  R@ @ R> 4 + @ #2,
			THEN
		ELSE
			R> 3 + C@ op3,
		THEN ;

-1 02 04 8000 2op2 ADD,
 0 0A 0C 8008 2op2 OR,
-1 12 14 8010 2op2 ADC,
-1 1A 1C 8018 2op2 SBB,
 0 22 24 8020 2op2 AND,
-1 2A 2C 8028 2op2 SUB,
 0 32 34 8030 2op2 XOR,
-1 3A 3C 8038 2op2 CMP,

 0 84 A8 F600 2op2 TEST,

\ MOV

: a<>m,	 ( dest src --- [dest src] flag )
		OVER ?a OVER ?m AND
		IF  DROP FLIP A0 OR C,  disp @ ,  FALSE EXIT  THEN
		OVER ?m OVER ?a AND
		IF  FLIP A2 OR C,  disp @ , DROP  FALSE EXIT  THEN
		TRUE ;

: seg,	  ( dest src --- [dest src] flag )
		OVER ?s
		IF  B SWAP 8E00 OR op1,  FALSE EXIT  THEN
		DUP ?s
		IF  SWAP B SWAP 8C00 OR op1,  FALSE EXIT  THEN
		TRUE ;

: MOV,	  ( dest src --- )
		DUP # =
		IF  DROP  OVER ?r
		IF  SWAP
			DUP 7 AND 0B0 OR  OVER FLIP 3 SHIFT OR C,
			#1,
		ELSE  0C6 0 #2,  THEN
		ELSE
		a<>m, IF  seg, IF  8A op3,  THEN  THEN
		THEN ;

\ control structure

VARIABLE FR 14 ALLOT
CREATE $S 14 ALLOT

: FR!	   ( --- ; note fwd reference )
		HERE  FR @  DUP 14 U>
		ABORT" too many local forward references"
		FR + !  2 FR +! ;

: $:	( n --- )
		2* $S + HERE SWAP ! ;

: $	 ( n --- n | addr ; as direct addr operand if known )
		2* $S + @ ;

\ control structure

: CLR$		$S  0A 0 DO  I OVER !  2+  LOOP DROP  2 FR ! ;

: ?rel		( rel.addr --- )
		DUP 7F >  SWAP -80 <  OR
		ABORT" jump relative out of range" ;

: RESFR		FR @ 2
		?DO  FR I + @
		    DUP C@ $  DUP 0A U<
		    ABORT" unresolved local forward reference"
		    OVER 1+ -  DUP ?rel  SWAP C!
		2 +LOOP
		CLR$ ;

\ control structure

: rel,		( dest --- ; dest is direct addr or local label )
		DUP 0A U<
		IF  FR!  ELSE  HERE 1+ -  DUP ?rel
		THEN  C, ;

: X$		CREATE  C,  DOES>  C@ $ ;
: X$:		CREATE  C,  DOES>  C@ $: ;

0 X$ 0$		1 X$ 1$		2 X$ 2$		3 X$ 3$		4 X$ 4$
5 X$ 5$		6 X$ 6$		7 X$ 7$		8 X$ 8$		9 X$ 9$

0 X$: 0$:	1 X$: 1$:	2 X$: 2$:	3 X$: 3$:	4 X$: 4$:
5 X$: 5$:	6 X$: 6$:	7 X$: 7$:	8 X$: 8$:	9 X$: 9$:

\ control structure

: j,		CREATE  C,  DOES>  C@ C,  rel, ;

70 j, JO,	71 j, JNO,
72 j, JB,	73 j, JNB,	72 j, JNAE,	73 j, JAE,
74 j, JE,	75 j, JNE,	74 j, JZ,	75 j, JNZ,
76 j, JBE,	77 j, JNBE,	76 j, JNA,	77 j, JA,
78 j, JS,	79 j, JNS,
7A j, JP,	7B j, JNP,	7A j, JPE,	7B j, JPO,
7C j, JL,	7D j, JNL,	7C j, JNGE,	7D j, JGE,
7E j, JLE,	7F j, JNLE,	7E j, JNG,	7F j, JG,

0E0 j, LOOPNE,	0E1 j, LOOPE,	0E0 j, LOOPNZ,	0E1 j, LOOPZ,
0E2 j, LOOP,	0E3 j, JCXZ,

\ control structure

-1 CONSTANT NEAR
-2 CONSTANT FAR

: RET,		( type [offset] --- )
		DUP 0<
		IF  CASE
		       NEAR OF  0C3 C,  ENDOF
		        FAR OF  0CB C,  ENDOF  ?op
		    ENDCASE
		ELSE
		    CASE  SWAP
		       NEAR OF  0C2 C, ,  ENDOF
			FAR OF  0CA C, ,  ENDOF  ?op
		    ENDCASE
		THEN ;

\ control structure

-3 CONSTANT SHORT

: CALL,		( op --- )
		CASE
		    FAR OF  09A C,  , ,  ENDOF
		   NEAR OF  0E8 C,  HERE 2+ SWAP - ,  ENDOF
			    0FF10 op1,  0
		ENDCASE ;

: JMP,		( op --- )
		CASE
		    FAR OF  0EA C,  , ,  ENDOF
		  SHORT OF  0EB C,  rel,  ENDOF
		   NEAR OF  0E9 C,  HERE 2+ SWAP - ,  ENDOF
			    0FF20 op1,  0
		ENDCASE ;

\ macros: next, rpush, rpop,

: NEXT,		( --- ) ;

: RPUSH,	( op --- )
		BP DEC, BP DEC,  [BP] SWAP MOV, ;

: RPOP,		( op --- )
		[BP] MOV,  BP INC, BP INC, ;

\ code / end-code / next

: END-CODE	( context --- )
		?EXEC  ?CSP RESFR  CONTEXT !  SMUDGE ; IMMEDIATE

: NEXT		( context --- )
		NEXT,  [COMPILE] END-CODE ; IMMEDIATE

FORTH DEFINITIONS ASSEMBLER

: CODE		( --- context )
		?EXEC  CONTEXT @ [COMPILE] ASSEMBLER  !CSP CLR$
		CREATE SMUDGE
		direct IFTRUE  -3 ALLOT
		OTHERWISE  HERE DUP 2- !  IFEND ; IMMEDIATE
