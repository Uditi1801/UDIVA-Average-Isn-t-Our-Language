#include "globals.h"

// --- QUIZ QUESTION COUNTS ---
int questions_count[NUM_TOPICS] = {3, 3, 3, 3, 3};

// --- ICON STORAGE ---
bitmap icon_chat, icon_dashboard, icon_home, icon_next,
       icon_previous, icon_send, icon_settings, icon_star, icon_theme;

// --- LOAD ICONS (correct folder) ---
void load_icons()
{
    icon_chat       = load_bitmap("chat_icon",       "images/icons/chat.png");
    icon_dashboard  = load_bitmap("dash_icon",       "images/icons/dashboard.png");
    icon_home       = load_bitmap("home_icon",       "images/icons/home.png");
    icon_next       = load_bitmap("next_icon",       "images/icons/next.png");
    icon_previous   = load_bitmap("prev_icon",       "images/icons/previous.png");
    icon_send       = load_bitmap("send_icon",       "images/icons/send.png");
    icon_settings   = load_bitmap("settings_icon",   "images/icons/settings.png");
    icon_star       = load_bitmap("star_icon",       "images/icons/star.png");
    icon_theme      = load_bitmap("theme_icon",      "images/icons/theme.png");
}

// --- APP STATE ---
AppState app_state = HOME;
int current_topic = 0;

// --- TOPIC DATA ---
Topic topics[NUM_TOPICS] = {
    {"Variables", "Storing values with names.", 0},
    {"If Statements", "Making decisions in code.", 0},
    {"Loops", "Repeating logic.", 0},
    {"Arrays", "Handling collections of items.", 0},
    {"Functions", "Reusable code blocks.", 0}
};

// --- PLAYER ---
PlayerStats stats {0,0,0};

// --- QUIZ DATA ---
QuizQuestion quizzes[NUM_TOPICS][MAX_QUESTIONS] =
{
    {{"What does a variable do?", {"Store values","Draw shapes","Run code","Make a window"},0,-1},
     {"Which operator assigns a value?", {"==","=","+=","->"},1,-1},
     {"Which type stores whole numbers?", {"float","string","int","bool"},2,-1}},

    {{"Purpose of an if statement?", {"Repeat code","Make decisions","Store values","Print text"},1,-1},
     {"Keyword for alternate path?", {"else","for","switch","case"},0,-1},
     {"Condition used by if must be:", {"always true","boolean expression","loop","function"},1,-1}},

    {{"Best loop for fixed iterations?", {"while","for","if","switch"},1,-1},
     {"While loop runs while:", {"condition true","user presses key","never","counter fixed"},0,-1},
     {"Keyword exits loop?", {"continue","break","stop","exit"},1,-1}},

    {{"Array stores:", {"One value","Multiple","Only chars","Only functions"},1,-1},
     {"Array indexes start at:", {"0","1","A","-1"},0,-1},
     {"First element of a?", {"a[1]","a(0)","a[0]","first(a)"},2,-1}},

    {{"Function is used to:", {"Repeat code","Store values","Reuse logic","Draw"},2,-1},
     {"Return value with:", {"return","stop","break","yield"},0,-1},
     {"Parameters allow:", {"Pass values","Exit loop","Print","None"},1,-1}},
};

// --- FUNCTIONS ---
int calculate_level() { return stats.xp / 50 + 1; }

void add_xp(int amount)
{
    stats.xp += amount;
    if (stats.xp < 0) stats.xp = 0;
}
