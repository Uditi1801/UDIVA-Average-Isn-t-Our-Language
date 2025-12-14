#ifndef UI_H
#define UI_H

#include <string>       // <-- REQUIRED FIX
using std::string;

// UI Screens declarations
void draw_home();
void screen_topics();
void screen_dashboard();
void open_chat();
void screen_learning();

void run_quiz_for_topic(int topic_idx);

// AI Bridge function
string get_ai_reply(const string &input);

#endif
