#ifndef GLOBALS_H
#define GLOBALS_H

#include <string>
#include "splashkit.h"
using namespace std;

// --- WINDOW SIZE ---
const int WINDOW_W = 900;
const int WINDOW_H = 600;
const string WINDOW_TITLE = "UDIVA — Because Average Isn't Our Language";



// --- ICONS (extern declarations only) ---
extern bitmap icon_chat;
extern bitmap icon_dashboard;
extern bitmap icon_home;
extern bitmap icon_next;
extern bitmap icon_previous;
extern bitmap icon_send;
extern bitmap icon_settings;
extern bitmap icon_star;
extern bitmap icon_theme;

void load_icons();

// --- APP STATES ---
enum AppState
{
    HOME,
    TOPICS,
    CHAT,
    DASHBOARD,
    QUIZ,
    LEARNING
};

// --- TOPICS ---
struct Topic
{
    string name;
    string description;
    int status;
};

const int NUM_TOPICS = 5;

// --- PLAYER DATA ---
struct PlayerStats
{
    int xp;
    int sessions;
    int topics_completed;
};

// --- QUIZ STRUCT ---
const int MAX_QUESTIONS = 3;

struct QuizQuestion
{
    string question;
    string options[4];
    int correct_option;
    int user_answer;
};

// --- GLOBALS ---
extern AppState app_state;
extern Topic topics[NUM_TOPICS];
extern int current_topic;
extern PlayerStats stats;

extern QuizQuestion quizzes[NUM_TOPICS][MAX_QUESTIONS];
extern int questions_count[NUM_TOPICS];


// --- FUNCTIONS ---
int calculate_level();
void add_xp(int amount);

#endif
