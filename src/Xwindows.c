/*
 * This file is part of the portable Forth environment written in ANSI C.
 * Copyright (C) 1993  Dirk Uwe Zoller
 *
 * This library is free software; you can redistribute it and/or
 * modify it under the terms of the GNU Library General Public
 * License as published by the Free Software Foundation; either
 * version 2 of the License, or (at your option) any later version.
 *
 * This library is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU Library General Public License for more details.
 *
 * You should have received a copy of the GNU Library General Public
 * License along with this library; if not, write to the Free
 * Software Foundation, Inc., 675 Mass Ave, Cambridge, MA 02139, USA.
 *
 * This file is version 0.9.1 of 15-Dec-93
 * Check for the latest version of this package via anonymous ftp at
 *	roxi.rz.fht-mannheim.de
 *	/pub/unix/languages/pfe-VERSION.tar.gz
 * Please direct any comments via internet to
 *	duz@roxi.rz.fht-mannheim.de.
 * Thank You.
 */
/*
 * Xwindows.c --- experimental usage of X-Windows for pfe
 * (duz 08Dez93)
 */

#include <X11/Xlib.h>
#include <X11/Xutil.h>
#include <X11/Xos.h>
#include <X11/Xatom.h>

#include <stdio.h>
#include <stdarg.h>

#include "forth.h"


typedef struct
{
  Display	*display;
  int		screen_num;
  int		display_width;
  int		display_height;
  Window	win;
  GC		*gc;
}
window;

static void
NoMemError (void)
{
  abortq ("failure allocating memory");
}

static void
connect_to_display (char *display_name, window *win)
{
  /* Connect to X-server: */
  if ((win->display = XOpenDisplay (display_name)) == NULL)
    abortq ("Cannot connect to X server %s", XDisplayName (display_name));

  /* Get screen size from display structure macro: */
  win->screen_num = DefaultScreen (win->display);
  win->display_width = DisplayWidth (win->display, win->screen_num);
  win->display_height = DisplayHeight (win->display, win->screen_num);
}

static Window
open_window (char *window_name, char *icon_name,
	     unsigned x, unsigned y, unsigned width, unsigned height,
	     unsigned border_width,
	     window *win)
{
  XTextProperty windowName;
  XTextProperty iconName;
  XSizeHints *size_hints;
  XWMHints *wm_hints;
  XClassHint *class_hint;

  win->win = XCreateSimpleWindow
    (win->display,
     RootWindow (win->display, win->screen_num),
     x, y, width, height,
     border_width,
     BlackPixel (win->display, win->screen_num),
     WhitePixel (win->display, win->screen_num));

  /* Create pixmap of depth 1 (bitmap) for icon: */
  icon_pixmap = XCreateBitmapFromData
    (win->display, win->win,
     icon_bitmap_bits, icon_bitmap_width, icon_bitmap_height);

  if (XStringListToTextProperty (&window_name, 1, &windowName) == 0)
    ErrorExit ("structure allocation for %s failed", window_name);
  if (XStringListToTextProperty (&icon_name, 1, &iconName) == 0)
    ErrorExit ("structure allocation for %s failed", icon_name);

  if ((size_hints = XAllocSizeHints ()) == NULL)
    NoMemError ();
  size_hints->flags = PPosition | PSize | PMinSize;
  size_hints->min_width = 300;
  size_hints->min_height = 200;

  if ((wm_hints = XAllocWMHints ()) == NULL)
    NoMemError ();
  wm_hints->icon_pixmap = icon_pixmap;
  wm_hints->initial_state = NormalState;
  wm_hints->input = True;
  wm_hints->flags = StateHint | IconPixmapHint | InputHint;

  if ((class_hint = XAllocClassHint ()) == NULL)
    NoMemError ();
  class_hints->res_name = progname;
  class_hints->res_class = "pfe";

  XSetWMProperties
    (display, win, &windowName, &iconName,
     progname, 1,
     size_hints, wm_hints, class_hints);

  /* Display Window: */
  XMapWindow (display, win);

  return win;
}

static void
load_font (const char *fontname, XFontStruct **font_info)
{
  if ((*font_info = XLoadQueryFont (display, fontname)) == NULL)
    ErrorExit ("cannot open %s font", fontname);
}

static void
getGC (Window win, GC *gc, XFontStruct *font_info)
{
  unsigned long valuemask = 0;
  XGCValues values;
  unsigned int line_width = 6;
  int line_style = LineOnOffDash;
  int cap_style = CapRound;
  int join_style = JoinRound;
  int dash_offset = 0;
  static char dash_list [] = { 12, 24 };
  int list_length = 2;

  /* Create default Graphics Context */
  *gc = XCreateGC (display, win, valuemask, &values);

  /* Specify font: */
  XSetFont (display, *gc, font_info->fid);

  /* Specify black foreground since default window background
     is white and default foreground is undefined: */
  XSetForeground (display, *gc, BlackPixel (display, screen_num));

  /* Set line attributes: */
  XSetLineAttributes
    (display, *gc, line_width, line_style, cap_style, join_style);
  XSetDashes
    (display, *gc, dash_offset, dash_list, list_length);
}

void
load_font (XFontStruct **font_info)
{
  static char fontname [] = "9x15";
  /* load font and get font information structure */
  if ((*font_info = XLoadQueryFont (display, fontname)) == NULL)	
    ErrorExit ("cannot open %s font", fontname);
}

