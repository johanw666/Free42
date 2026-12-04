/*****************************************************************************
 * Free42 -- an HP-42S calculator simulator
 * Copyright (C) 2004-2026  Thomas Okken
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License, version 2 or 3,
 * as published by the Free Software Foundation.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program; if not, see http://www.gnu.org/licenses/.
 *****************************************************************************/

#ifdef __OBJC__

#import <Cocoa/Cocoa.h>

void skin_menu_update(NSMenu *skinMenu);
bool skin_load(long *width, long *height);

#define KEYMAP_MAX_MACRO_LENGTH 31
#define MAX_MATCH_QUALITY 63
struct keymap_entry {
    bool ctrl;
    bool alt;
    bool shift; 
    bool numpad;
    bool cshift; 
    unsigned short keychar;
    unsigned char macro[KEYMAP_MAX_MACRO_LENGTH + 1];
    int match(unsigned short keychar, unsigned short shifted_keychar,
              bool ctrl, bool alt, bool shift, bool numpad, bool cshift);
};
keymap_entry *parse_keymap_entry(bool old_style, char *line, int lineno);

void skin_repaint(NSRect *rect, bool shortcuts);
void skin_update_annunciator(int which, int state);
void skin_find_key(int x, int y, bool cshift, int *key, int *code);
int skin_find_skey(int ckey, bool cshift);
unsigned char *skin_find_macro(int ckey, int *type);
keymap_entry *skin_keymap_lookup(unsigned short keychar, unsigned short shifted_keychar,
                                 bool ctrl, bool alt, bool shift, bool numpad, bool cshift, int *quality);
int skin_find_shifted_code(int code);
void skin_set_pressed_key(int skey);
void skin_display_blitter(const char *bits, int bytesperline, int x, int y,
                                 int width, int height);
void skin_repaint_display();
void skin_get_size(int *width, int *height);

#endif

struct SkinColor {
    unsigned char r, g, b, pad;
};

#define IMGTYPE_MONO 1
#define IMGTYPE_GRAY 2
#define IMGTYPE_COLORMAPPED 3
#define IMGTYPE_TRUECOLOR 4

int skin_getchar();
void skin_rewind();
bool skin_init_image(int type, int ncolors, const SkinColor *colors,
                     int width, int height);
void skin_put_pixels(unsigned const char *data);
void skin_finish_image();

