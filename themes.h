#ifndef THEMES_H
#define THEMES_H

#include "splashkit.h"
#include "globals.h"
void init_assets();


// ---------- Theme struct ----------

struct Theme
{
    color bg;        // background
    color text;      // main text
    color text_sub;  // secondary / subtle text
    color panel;     // panels / cards
    color btn_bg;    // button background
    color gold;      // gold / highlight
    color accent;    // accent / glow
};

// global active theme + index
extern Theme current_theme;
extern int theme_index;

// icons (optional – you can ignore them in UI if you want)
extern bitmap icon_topics;
extern bitmap icon_chat;
extern bitmap icon_quiz;
extern bitmap icon_theme;

// theme control
void apply_theme_for_topic(int idx);
void cycle_theme();
void init_assets();

#endif
