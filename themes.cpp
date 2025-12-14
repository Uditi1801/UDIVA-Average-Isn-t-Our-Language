#include "themes.h"
using namespace std;

// current theme + index
int theme_index = 0;
Theme current_theme;


// ---------- 5 Signature Themes ----------
//
// 0 – Velvet Executive (primary / chef’s kiss)
// 1 – Minimal Frost
// 2 – Dark Academia
// 3 – Cyber Violet
// 4 – Rose Gold Executive
//
// Mapped in order to topics[0..4]

static Theme topic_themes[NUM_TOPICS] =
{
    // 0 — VELVET EXECUTIVE
    // deep plum-black, ivory text, soft mauve, gold + violet accent
    {
        rgb_color(12, 7, 20),      // bg
        rgb_color(244, 236, 255),  // text
        rgb_color(178, 160, 195),  // text_sub
        rgb_color(24, 14, 36),     // panel
        rgb_color(38, 22, 56),     // btn_bg
        rgb_color(205, 176, 118),  // gold
        rgb_color(177, 132, 230)   // accent
    },

    // 1 — MINIMAL FROST (clean CEO)
    // charcoal + cool steel, crisp white, icy accent
    {
        rgb_color(10, 12, 18),     // bg
        rgb_color(235, 238, 245),  // text
        rgb_color(165, 175, 190),  // text_sub
        rgb_color(20, 24, 32),     // panel
        rgb_color(32, 38, 50),     // btn_bg
        rgb_color(200, 210, 230),  // “gold” = cool highlight here
        rgb_color(120, 170, 220)   // accent (ice blue)
    },

    // 2 — DARK ACADEMIA
    // ink-brown, parchment text, burgundy + antique gold
    {
        rgb_color(17, 12, 8),      // bg
        rgb_color(239, 229, 210),  // text
        rgb_color(186, 168, 140),  // text_sub
        rgb_color(30, 22, 16),     // panel
        rgb_color(48, 35, 26),     // btn_bg
        rgb_color(201, 168, 96),   // gold
        rgb_color(150, 70, 70)     // accent (burgundy)
    },

    // 3 — CYBER VIOLET
    // deep black, neon violet & magenta accent
    {
        rgb_color(4, 2, 10),       // bg
        rgb_color(230, 225, 255),  // text
        rgb_color(180, 160, 220),  // text_sub
        rgb_color(16, 8, 30),      // panel
        rgb_color(32, 12, 60),     // btn_bg
        rgb_color(190, 140, 255),  // gold (here = bright violet)
        rgb_color(255, 80, 155)    // accent (neon magenta)
    },

    // 4 — ROSE GOLD EXECUTIVE
    // soft neutral, rose gold edges, warm cream
    {
        rgb_color(14, 10, 12),     // bg
        rgb_color(245, 236, 232),  // text
        rgb_color(190, 170, 165),  // text_sub
        rgb_color(28, 20, 24),     // panel
        rgb_color(44, 30, 36),     // btn_bg
        rgb_color(204, 150, 115),  // gold (rose-gold)
        rgb_color(192, 120, 140)   // accent (soft blush)
    }
};

// ---------- Apply theme based on topic index ----------

void apply_theme_for_topic(int idx)
{
    if (idx < 0 || idx >= NUM_TOPICS) return;

    current_theme = topic_themes[idx];
    theme_index = idx;
}

// manual theme cycle (if you ever add a “change theme” button)
void cycle_theme()
{
    theme_index = (theme_index + 1) % NUM_TOPICS;
    apply_theme_for_topic(theme_index);
}

// ---------- Asset loading (icons) ----------

void init_assets()
{
    // These will crash at runtime if the PNGs are missing,
    // so if you don’t have the files yet, comment these out.

    // icon_topics = load_bitmap("icon_topics", "topics.png");
    // icon_chat   = load_bitmap("icon_chat",   "chat.png");
    // icon_quiz   = load_bitmap("icon_quiz",   "quiz.png");
    // icon_theme  = load_bitmap("icon_theme",  "theme.png");
}
