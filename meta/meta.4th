\
\ meta.4 ---	A Forth Metacompiler
\
\ (duz 06Nov93)
\

ONLY FORTH DEFINITIONS HEX

C" META" FIND NIP [IF]  FORGET META  [THEN]
VOCABULARY META  ONLY FORTH ALSO META DEFINITIONS

1 CELLS VALUE		H-WIDTH	\ width of cell, host
1 SP@ C@ NIP 1 = VALUE	H-LO1ST	\ byte order, host intel-like

H-WIDTH VALUE T-WIDTH		\ width of cell, target
H-LO1ST VALUE T-LO1ST		\ byte order, target intel-like

: EOF?		\ flag ---	\ if true: unexpected end of file
		IF  -39 THROW  THEN ;

\ ============================================================================
\ Access target memory:
\ ============================================================================

0 VALUE T-ADDRESS-SPACE		\ where we keep the target
0 VALUE T-SIZE			\ size of the target address space
0 VALUE T-ORIGIN		\ where the target is assumed to be located


: SWAP-2-BYTES	\ n1 --- n2	\ change byte order, 2 byte cell
		DUP 8 RSHIFT
		SWAP 0FF AND 8 LSHIFT OR ;

: SWAP-4-BYTES	\ n1 --- n2	\ change byte order, 4 byte cell
		DUP 10 RSHIFT SWAP-2-BYTES
		SWAP 0FFFF AND SWAP-2-BYTES 10 LSHIFT OR ;

: T-ADDR-TEST	\ t-addr --- t-addr
		T-ORIGIN - DUP 0< OVER T-SIZE >= OR
		ABORT" target address out of range" ;

: T-ADDR>ADDR	\ t-addr --- addr
		T-ADDR-TEST  T-ORIGIN - T-ADDRESS-SPACE + ;

: ADDR>T-ADDR	\ addr --- t-addr
		T-ADDRESS-SPACE - T-ORIGIN +  T-ADDR-TEST ;

: T-C!		\ char t-addr ---
		T-ADDR>ADDR C! ;

: T-W!		\ word t-addr ---
		H-LO1ST T-LO1ST <> IF  SWAP SWAP-2-BYTES SWAP  THEN
		T-ADDR>ADDR W! ;

: T-!		\ cell t-addr ---
		T-WIDTH 2 = IF  W! EXIT  THEN
		H-LO1ST T-LO1ST <> IF  SWAP SWAP-4-BYTES SWAP  THEN
		T-ADDR>ADDR ! ;

: T-C@		\ t-addr --- char
		T-ADDR>ADDR C@ ;

: T-W@		\ t-addr --- word
		T-ADDR>ADDR W@  H-LO1ST T-LO1ST <> IF  SWAP-2-BYTES  THEN ;

: T-@		\ t-addr --- cell
		T-WIDTH 2 = IF  T-W@ EXIT  THEN
		T-ADDR>ADDR @  H-LO1ST T-LO1ST <> IF  SWAP-4-BYTES  THEN ;


\ ============================================================================
\ Target dictionary
\ ============================================================================

VARIABLE T-DP
VARIABLE T-CONTEXT
VARIABLE T-CURRENT
VARIABLE T-FORTH
VARIABLE T-STATE

: T-DICTIONARY	\ size ---
		TO T-SIZE
		HERE TO T-ADDRESS-SPACE
		T-SIZE ALLOT
		T-ADDRESS-SPACE T-DP ! ;

: T-HERE	T-DP @ ;
: T-C,		T-HERE T-C!  1 T-DP +! ;
: T-W,		T-HERE T-W!  2 T-DP +! ;
: T-,		T-HERE T-!  T-WIDTH T-DP +! ;

: T-S,		\ addr cnt --- ; compile string w/o countbyte into target
		T-HERE T-ADDR>ADDR SWAP  DUP T-ALLOT T-ALIGN  CMOVE ;

: T-CS,		\ addr cnt --- ; compile counted string into target
		DUP T-CS, T-S, ;

\ ============================================================================
\ Symbol Table
\ ============================================================================

VOCABULARY M-SYMBOLS

: SYMBOL	CURRENT @ GET-ORDER
		ONLY FORTH ALSO M-SYMBOLS DEFINITIONS CREATE
		SET-ORDER CURRENT ! ;

: T-LITERAL	CASE T-STATE @
		    1 OF
			T-COMPILE T-LIT  T-,
		    ENDOF
		ENDCASE ;

: T-EQU		SYMBOL , IMMEDIATE DOES> @ T-LITERAL ;
: T-LABEL	T-HERE T-EQU ;

: ISSPACE	\ char --- flag
		CASE
		    BL OF  TRUE  ENDOF
		     9 OF  TRUE  ENDOF
		    10 OF  TRUE  ENDOF
		    12 OF  TRUE  ENDOF
		    13 OF  TRUE  ENDOF
		    FALSE SWAP
		ENDCASE ;

: MATCH-DELIM	\ c1 c2 --- flag
		DUP BL = IF  DROP ISSPACE  ELSE  =  THEN ;

: SKIP-DELIM	\ addr cnt del --- addr' cnt'
		>R
		BEGIN
		    DUP
		WHILE
		    OVER C@ R@ MATCH-DELIM
		WHILE
		    SWAP CHAR+ SWAP 1-
		REPEAT THEN
		R> DROP ;

: SCAN-DELIM	\ addr cnt del --- addr' cnt'
		>R
		BEGIN
		    DUP
		WHILE
		    OVER C@ R@ MATCH-DELIM INVERT
		WHILE
		    SWAP CHAR+ SWAP 1-
		REPEAT THEN
		R> DROP ;

: T-WORD	\ char ---
		>R SOURCE			\ addr0 cnt0 // char
		R@ SKIP-DELIM			\ addr1 cnt1 // char
		2DUP R> SCAN-DELIM		\ addr1 cnt1 addr2 cnt2
		SOURCE NIP OVER - >IN +!	\ advance in input
		NIP SWAP - >R			\ addr1 // cnt2-cnt1
		R@ T-HERE T-C!			\ store count byte
		T-HERE CHAR+ R@ CMOVE		\ store string
		0				\ store NUL at end of string
		T-HERE R> 1+ CHARS +
		T-C! ;

: T-CREATE	SAVE-INPUT
		PASS1 IF
		    ALSO M-SYMBOLS DEFINITIONS
		    RESTORE-INPUT
		    BL PARSE ?DUP 0= EOF?	\ addr cnt
		    T-CURRENT @ DUP @ T-HERE ROT ! -ROT
		    DUP 0A0 OR T-C, T-S, T-, ;
