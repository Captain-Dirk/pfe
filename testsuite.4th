\
\ test.4th ---	tests to verify the proper operation
\		of the portable forth environment
\ (duz 05Aug93)
\

ONLY FORTH ALSO DEFINITIONS

CR
CR .( running "tester.fr" and "core.fr")
CR .( =================================)
CR

S" test/tester.fr" INCLUDED
S" test/core.fr"   INCLUDED


EXTENSIONS ALSO FORTH

CR
CR .( testing pfe extensions:)
INCLUDE test/defs.4th
WAIT

\ display environment
INCLUDE test/environ.4th

WAIT

CR
CR .( More tests:)
CR .( ===========)
CR

INCLUDE test/stack.4th		WAIT
INCLUDE test/compare.4th	WAIT
INCLUDE test/arith.4th		WAIT
INCLUDE test/float.4th		WAIT
INCLUDE test/exception.4th	WAIT
INCLUDE test/intactv.4th	WAIT


CR
CR .( Finally some benchmarks:)
CR .( ========================)
CR

USING test/benchm.blk  1 LOAD	WAIT

CR
CR .( This should be nicely formatted FORTH-source:)
CR .( =============================================)
CR

SEE DO-PRIME			WAIT

CR
CR .( System survived so far?)
CR .( Fine!)
CR

CR BYE
