\
\ test/stack.4th ---	test stack and return stack operators
\ (duz 05Aug93)
\
\ $Id: stack.4th,v 1.1.1.1 1997/01/19 20:28:46 duz Exp $

CR .( stack operators) CR .(    )

N1 N2		DROP	=N1		D SPACE
N1 N2		DUP	=N2 =N2 =N1	D SPACE
N1 N2		?DUP	=N2 =N2 =N1	D SPACE
N1 0		?DUP	0= Y =N1	D SPACE
N1 N2		SWAP	=N1 =N2		D SPACE
N1 N2		OVER	=N1 =N2 =N1	D SPACE
N1 N2 N3	ROT	=N1 =N3 =N2	D SPACE
N1 N2		NIP	=N2		D SPACE
N1 N2		TUCK	=N2 =N1 =N2	D SPACE
N1 N2 N3	-ROT	=N2 =N1 =N3	D CR .(    )

D1 D2		2DROP	=D1		D SPACE
D1 D2		2DUP	=D2 =D2 =D1	D SPACE
D1 D2		2SWAP	=D1 =D2		D SPACE
D1 D2		2OVER	=D1 =D2 =D1	D SPACE
D1 D2 D3	2ROT	=D1 =D3 =D2	D SPACE
