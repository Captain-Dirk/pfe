\
\ library.4th ---	Library code for pfe.
\
\ (duz 22May94)
\


\ =======================================================================
\ METHODS>, object oriented extensions by Terry Rayburn
\ aus 4. Dimension 3/87 S. 26ff
\ =======================================================================

: METHODS>	\ is used in the form CREATE ... METHODS> to create an
		\ object whose run-time operators follow in a table.
		\ The basic behavior of a methods definition is to return
		\ the address of it's parameter area whenever the object
		\ is invoked
		POSTPONE DOES>  POSTPONE EXIT
		; IMMEDIATE

: [METHOD]:	\ creates generic early binding (compile-time) operators
		\ that know how to find the object-specific behavior of
		\ the word compiled just before them. The CFA of a METHODS>
		\ object points to a code stub just before the table of
		\ operations.
		\ These words compile the specific behavior, so cannot
		\ be used interactively.
		CREATE	CELLS , IMMEDIATE
		DOES>	@ HERE
