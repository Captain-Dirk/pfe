/*-
 * vocs.c ---		Vocabularies and lists of words to preload.
 * (duz 18Apr94)
 *
 * $Id: vocs.c,v 1.1.1.1 1997/01/19 20:28:46 duz Exp $
 */

#include "forth.h"
#include "support.h"

extern const Words
  core_words,		block_words,
  double_words,		exception_words,
  facility_words,	file_words,
  floating_words,	locals_words,
  memory_words,		toolkit_words,
  search_words,		string_words,
  forth_83_words,	lpf83_words,
  misc_words,		debug_words,
  shell_words,		system_words,
  your_words;

static const Words *const only_sets [] =
{
  &search_words
};

static const Words *const forth_sets [] =
{
  &core_words,		&block_words,
  &double_words,	&exception_words,
  &facility_words,	&file_words,
  &floating_words,	&locals_words,
  &memory_words,	&toolkit_words,
  &string_words
};

static const Words *const extensions_sets [] =
{
  &forth_83_words,	&lpf83_words,
  &misc_words,		&debug_words,
  &system_words,	&shell_words,
  &your_words
};

preloadList only_list =
	{ DIM (only_sets), only_sets };
preloadList forth_list =
	{ DIM (forth_sets), forth_sets };
preloadList extensions_list =
	{ DIM (extensions_sets), extensions_sets };

const preloadList *preload_list [] =
{
  &only_list, &forth_list, &extensions_list
};

const int preload_lists = DIM (preload_list);
