\
\ some_ideas.4th --- collected interesting ideas.
\


\ Michael Prümm posted this to comp.lang.forth:

OCTAL
: ONES  \ uint32 - numbits ; calculates number of 1-bits in uint32
	DUP 1 RSHIFT 33333333333 AND
	DUP 1 RSHIFT 33333333333 AND + -
	DUP 3 RSHIFT  +  30707070707 AND 0 77 UM/MOD DROP ;

int
ones (int n)
{
a = n >> 1 & 033333333333;
b = a >> 1 & 033333333333;

n - (n >> 1) &
}