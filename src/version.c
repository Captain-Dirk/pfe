/*-
 * version.c ---	This file is touched everytime pfe is compiled.
 * (duz 19Feb94)
 *
 * $Id: version.c,v 1.1.1.1 1997/01/19 20:28:46 duz Exp $
 */

#include "support.h"

char version_string [] =
	"A portable Forth environment written in C. "
	"Version "VERSION" of "DATE"";

char rcs_id [] = "$Id";

char copyright_string [] =
	"\nWritten by Dirk Uwe Zoller 1993-1995."
	"\nCopyright Free Software Foundation 1995.";

char license_string [] =
	"\n"
	"\nThis program is free software; you can redistribute it and/or"
	"\nmodify it under the terms of the GNU Library General Public"
	"\nLicense as published by the Free Software Foundation; either"
	"\nversion 2 of the License, or (at your option) any later version. ";

char warranty_string [] =
	"\n"
	"\nThis program is distributed in the hope that it will be useful,"
	"\nbut WITHOUT ANY WARRANTY; without even the implied warranty of"
	"\nMERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the GNU"
	"\nLibrary General Public License for more details."
	"\n"
	"\nYou should have received a copy of the GNU Library General Public"
	"\nLicense along with this program; if not, write to the Free Software"
	"\nFoundation, Inc., 675 Mass Ave, Cambridge, MA 02139, USA. ";

char compile_date [] = __DATE__;
char compile_time [] = __TIME__;

uCell
pfe_version_code (void)
/* return a magic-number identifiing the exact version */
{
  static char *str [] = { version_string, compile_date, compile_time };
  uCell n = 0;
  int i;
  char *p;

  for (i = 0; i < DIM (str); i++)
    for (p = str [i]; *p; p++)
      n = n * 7 + *p - '@';
  return n;
}
