if [ 1 = 0 ]; then

echo "guessing config.h for ${system=$1} assuming:" >&2

#
# Set INCDIR and LIBDIR according to your system.
# Default to /usr/include and /usr/lib.
# On DOS and OS/2 there may be several different compilers on several drives.
# The little hack below works on my installation (default paths, any drive).
# If it doesn't on your's, define the variables by hand.
#

if [ -z "$INCDIR" -o -z "$LIBDIR" ]
then
  case $system in
    WATCOM*)
      # any system with Watcom C is DOS or OS/2 or NT
      for drive in C: D: E: F: G: H: I: J: K: X: Y: Z:
      do
	if [ -d $drive/WATCOM/H ]
	then
	  INCDIR=$drive/WATCOM/H
	  LIBDIR=$drive/WATCOM/LIB386
	  break
	fi
      done
      cpp=wcpp
      ;;
    EMX)
      # EMX installs by default in \emx
      for drive in C: D: E: F: G: H: I: J: K: X: Y: Z:
      do
	if [ -d $drive/emx/include ]
	then
	  INCDIR=$drive/emx/include
	  LIBDIR=$drive/emx/lib
	  break
	fi
      done
      cpp="cc -E"
      ;;
    NeXTstep)
      # all subdirectories of /usr/include except /usr/include/g++
      INCDIR=/usr/include/'[^g][^+][^+]*'
      LIBDIR=/usr/lib
      cpp="cc -E"
      ;;
    *)
      INCDIR=/usr/include
      LIBDIR=/usr/lib
      cpp="cc -E"
      ;;
  esac
fi

echo INCDIR=$INCDIR >&2
echo LIBDIR=$LIBDIR >&2

else

echo "guessing config.h for ${system=$1}" >&2

fi

if [ 1 = 0 ]; then
# check if a termcap library is available:
if hasinc termcap.h
then
  for i in $LIBDIR/*termc*
  do
    if [ $i != "$LIBDIR/*termc*" ]
    then
      define HAVE_TERMCAP
      break
    fi
  done
fi
fi
