/*-
 * lined.h ---		Declarations for line editor.
 * (duz 08Jun93)
 *
 * $Id: lined.h,v 1.1.1.1 1997/01/19 20:28:45 duz Exp $
 */

/* Simple input of one line only: initialize the members string and
   max_length and all others with 0, then call lined().

   For luxury: before first call to lined() initialize history and
   history_max with a static or malloc()-ed memory area, all others
   with 0.  Then don't touch the components between further calls to
   lined() */

struct lined
{
  char *string;			/* where to place the result */
  int max_length;		/* maximum chars to input */
  char *history;		/* where the history is kept */
  int history_max;		/* size of history area */
  int (*complete)		/* called on tab key for completion */
    (char *in,			/* string typed so far */
     char *out,			/* possible completion */
     int display);		/* flag: display alternatives */
  void (**executes) (int);	/* NULL or list of functions bound to keys */
  int length;			/* output: how many chars actually typed */
  char overtype, caps, hidden;	/* flags */
  /* these are for internal use only: */
  int cursor,			/* position in the string */
  history_length,		/* how much history is available */
  history_read,			/* when using arrow up and down: */
  history_write;		/* where you are in that mass of strings. */
};

int lined (struct lined *l, char *dflt);
