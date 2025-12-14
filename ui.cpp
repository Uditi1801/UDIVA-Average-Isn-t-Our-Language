#include "ui.h"
#include "globals.h"
#include "themes.h"
#include "splashkit.h"
#include "save.h"

#include <sstream>
#include <vector>
#include <algorithm>
#include <string>

using namespace std;

// ---------- Status helper ----------
string status_text(int s)
{
    if (s == 1) return "Understood";
    if (s == 2) return "Needs Revision";
    return "Not Set";
}

// ---------- Mouse Detection ----------
bool mouse_over(double x, double y, double w, double h)
{
    return mouse_x() >= x && mouse_x() <= x + w &&
           mouse_y() >= y && mouse_y() <= y + h;
}

// ---------- Button with Optional Icon ----------
void pretty_button(const string &txt, double x, double y, double w, double h, bool hover, bitmap icon = nullptr)
{
    fill_rectangle(current_theme.btn_bg, x, y, w, h);
    draw_rectangle(hover ? current_theme.gold : current_theme.text_sub, x, y, w, h);

    if (icon == nullptr)
    {
        draw_text(txt, hover ? current_theme.gold : current_theme.text, x + 18, y + 10);
        return;
    }

    double icon_target = 22;
    double scale = icon_target / bitmap_width(icon);

    drawing_options opts = option_defaults();
    opts.scale_x = scale;
    opts.scale_y = scale;

    double icon_x = x + 12;
    double icon_y = y + (h/2 - (bitmap_height(icon) * scale)/2);

    draw_bitmap(icon, icon_x, icon_y, opts);

    draw_text(txt, hover ? current_theme.gold : current_theme.text, icon_x + icon_target + 12, y + 10);
}

// ---------- Section Titles ----------
void draw_title(const string &txt)
{
    draw_text(txt, current_theme.gold, 50, 35);
}

// ---------- Chat System ----------
vector<string> chat_history;
string chat_input = "";
int chat_scroll = 0;

extern string get_ai_reply(const string &input);

vector<string> wrap_text(const string &text, int max_chars)
{
    vector<string> lines;
    string word, line;
    stringstream ss(text);

    while (ss >> word)
    {
        string test = line.empty() ? word : line + " " + word;
        if ((int)test.size() > max_chars)
        {
            lines.push_back(line);
            line = word;
        }
        else line = test;
    }

    if (!line.empty()) lines.push_back(line);
    return lines;
}

void open_chat()
{
    if (chat_history.empty())
        chat_history.push_back("Udiva: I'm here. What do you want to understand?");

    bool run = true;

    while (run && !window_close_requested(WINDOW_TITLE))
    {
        process_events();
        chat_scroll += (int)(-mouse_wheel_scroll().y * 20);
        if (chat_scroll < 0) chat_scroll = 0;

        clear_screen(current_theme.bg);
        draw_title("Chat — Udiva");

        fill_rectangle(current_theme.panel, 40, 100, WINDOW_W - 80, WINDOW_H - 180);

        int y = 120 - chat_scroll;
        for (string &msg : chat_history)
        {
            bool user = msg.rfind("You:", 0) == 0;

            color bubble   = user ? current_theme.panel : current_theme.btn_bg;
            color outline  = user ? current_theme.gold  : current_theme.accent;
            color text_col = user ? current_theme.text  : current_theme.text_sub;

            auto lines = wrap_text(msg, 60);
            int h = lines.size() * 22 + 14;
            int w = WINDOW_W - 200;
            int x = user ? 60 : WINDOW_W - w - 60;

            fill_rectangle(bubble, x, y, w, h);
            draw_rectangle(outline, x, y, w, h);

            int ty = y + 6;
            for (string &l : lines)
            {
                draw_text(l, text_col, x + 12, ty);
                ty += 22;
            }

            y += h + 12;
        }

        int max_scroll = max(0, y - (WINDOW_H - 220));
        chat_scroll = min(chat_scroll, max_scroll);

        fill_rectangle(current_theme.panel, 40, WINDOW_H - 65, WINDOW_W - 160, 35);
        draw_text("> " + chat_input, current_theme.text, 55, WINDOW_H - 58);

        bool hover_send = mouse_over(WINDOW_W - 110, WINDOW_H - 65, 80, 35);
        pretty_button("Send", WINDOW_W - 110, WINDOW_H - 65, 80, 35, hover_send, icon_send);

        if (key_typed(BACKSPACE_KEY) && !chat_input.empty()) chat_input.pop_back();

        for (char c = 32; c <= 126; ++c)
            if (key_typed((key_code)c) && chat_input.size() < 70)
                chat_input += c;

        auto send_message = [&]()
        {
            if (chat_input.empty()) return;
            chat_history.push_back("You: " + chat_input);
            chat_history.push_back("Udiva: " + get_ai_reply(chat_input));
            chat_input.clear();
            chat_scroll = 99999;
        };

        if (key_typed(RETURN_KEY)) send_message();
        if (hover_send && mouse_clicked(LEFT_BUTTON)) send_message();
        if (key_typed(ESCAPE_KEY)) run = false;

        refresh_screen(60);
    }

    app_state = TOPICS;
}

// ---------- HOME SCREEN ----------
void draw_home()
{
    clear_screen(current_theme.bg);

    int w = 460, h = 260;
    int x = (WINDOW_W - w) / 2;
    int y = (WINDOW_H - h) / 2;

    fill_rectangle(current_theme.panel, x, y, w, h);
    draw_rectangle(current_theme.gold, x, y, w, h);

    draw_text("UDIVA", current_theme.gold, x + 40, y + 30);
    draw_text("Because average isn't our language.", current_theme.text_sub, x + 40, y + 65);

    bool hover_learn = mouse_over(x + 40, y + 120, 380, 50);
    bool hover_chat  = mouse_over(x + 40, y + 185, 380, 50);

    pretty_button("Start Learning", x + 40, y + 120, 380, 50, hover_learn, icon_home);
    pretty_button("Chat with UDIVA", x + 40, y + 185, 380, 50, hover_chat, icon_chat);

    if ((hover_learn && mouse_clicked(LEFT_BUTTON)) || key_typed(S_KEY))
        app_state = TOPICS;

    if ((hover_chat && mouse_clicked(LEFT_BUTTON)) || key_typed(C_KEY))
        app_state = CHAT;
}

// ---------- TOPICS SCREEN ----------
void screen_topics()
{
    clear_screen(current_theme.bg);
    draw_title("Topics");

    draw_text(topics[current_topic].name, current_theme.gold, 60, 120);
    draw_text(topics[current_topic].description, current_theme.text_sub, 60, 160);

    bool hover_learn     = mouse_over(60, 270, 240, 45);
    bool hover_chat      = mouse_over(320, 270, 240, 45);
    bool hover_quiz      = mouse_over(580, 270, 240, 45);
    bool hover_prev      = mouse_over(60, 340, 200, 45);
    bool hover_next      = mouse_over(270, 340, 200, 45);
    bool hover_understood = mouse_over(60, 410, 200, 45);
    bool hover_review     = mouse_over(270, 410, 200, 45);
    bool hover_dashboard  = mouse_over(60, 480, 200, 45);
    bool hover_home       = mouse_over(270, 480, 200, 45);

    pretty_button("Study",         60, 270, 240, 45, hover_learn, icon_home);
    pretty_button("Ask Udiva",     320, 270, 240, 45, hover_chat, icon_chat);
    pretty_button("Test Precision",580, 270, 240, 45, hover_quiz, icon_star);

    pretty_button("Previous",      60, 340, 200, 45, hover_prev, icon_previous);
    pretty_button("Next",          270, 340, 200, 45, hover_next, icon_next);

    pretty_button("Understood",    60, 410, 200, 45, hover_understood, icon_theme);
    pretty_button("Revisit",       270, 410, 200, 45, hover_review, icon_settings);

    pretty_button("Dashboard",     60, 480, 200, 45, hover_dashboard, icon_dashboard);
    pretty_button("Home",          270, 480, 200, 45, hover_home, icon_home);

    if (mouse_clicked(LEFT_BUTTON) && hover_learn)        app_state = LEARNING;
    if (mouse_clicked(LEFT_BUTTON) && hover_chat)         app_state = CHAT;
    if (mouse_clicked(LEFT_BUTTON) && hover_quiz)         app_state = QUIZ;
    if (mouse_clicked(LEFT_BUTTON) && hover_prev && current_topic > 0) current_topic--;
    if (mouse_clicked(LEFT_BUTTON) && hover_next && current_topic < NUM_TOPICS - 1) current_topic++;
    if (mouse_clicked(LEFT_BUTTON) && hover_understood)  { topics[current_topic].status = 1; save_progress(); }
    if (mouse_clicked(LEFT_BUTTON) && hover_review)      { topics[current_topic].status = 2; save_progress(); }
    if (mouse_clicked(LEFT_BUTTON) && hover_dashboard)     app_state = DASHBOARD;
    if (mouse_clicked(LEFT_BUTTON) && hover_home)          app_state = HOME;

    if (key_typed(ESCAPE_KEY)) app_state = HOME;
}

// ---------- Learning Screen ----------
void screen_learning()
{
    clear_screen(current_theme.bg);
    draw_title("Learn — " + topics[current_topic].name);

    draw_text("Learning content coming soon.", current_theme.text_sub, 60, 140);
    draw_text("Topic: " + topics[current_topic].description, current_theme.text, 60, 180);

    bool hover_back = mouse_over(60, WINDOW_H - 60, 160, 40);
    pretty_button("Back", 60, WINDOW_H - 60, 160, 40, hover_back, icon_previous);

    if (mouse_clicked(LEFT_BUTTON) && hover_back) app_state = TOPICS;
    if (key_typed(ESCAPE_KEY)) app_state = TOPICS;
}

// ---------- Dashboard ----------
void screen_dashboard()
{
    clear_screen(current_theme.bg);

    draw_title("Progress Suite");

    draw_text("Level: " + to_string(calculate_level()), current_theme.gold, 60, 90);
    draw_text("XP: " + to_string(stats.xp), current_theme.text_sub, 180, 90);

    int completed = 0;
    for(int i=0; i<NUM_TOPICS; i++)
        if(topics[i].status == 1) completed++;

    int bar_w = 500;
    double pct = (double)completed / NUM_TOPICS;

    fill_rectangle(current_theme.panel, 60, 140, bar_w, 18);
    fill_rectangle(current_theme.gold, 60, 140, bar_w * pct, 18);
    draw_rectangle(current_theme.text, 60, 140, bar_w, 18);

    draw_text("Progress: " + to_string(completed) + "/" + to_string(NUM_TOPICS),
              current_theme.text_sub, 60, 110);

    int card_x = 60, card_y = 200;

    for(int i = 0; i < NUM_TOPICS; i++)
    {
        bool hover = mouse_over(card_x, card_y, 220, 90);

        fill_rectangle( hover ? current_theme.accent : current_theme.panel, card_x, card_y, 220, 90 );
        draw_rectangle(current_theme.gold, card_x, card_y, 220, 90);

        draw_text(topics[i].name, current_theme.text, card_x + 12, card_y + 12);

        color stat_color = current_theme.text_sub;
        if(topics[i].status == 1) stat_color = COLOR_GREEN;
        if(topics[i].status == 2) stat_color = COLOR_YELLOW;

        draw_text(status_text(topics[i].status), stat_color, card_x + 12, card_y + 45);

        if(mouse_clicked(LEFT_BUTTON) && hover)
        {
            current_topic = i;
            apply_theme_for_topic(i);
            app_state = TOPICS;
        }

        card_x += 250;
        if(card_x + 220 > WINDOW_W - 60)
        {
            card_x = 60;
            card_y += 110;
        }
    }

    bool hover_chat    = mouse_over(60, WINDOW_H - 60, 200, 45);
    bool hover_topics  = mouse_over(280, WINDOW_H - 60, 200, 45);
    bool hover_exit    = mouse_over(500, WINDOW_H - 60, 200, 45);

    pretty_button("Speak to Udiva", 60, WINDOW_H - 60, 200, 45, hover_chat, icon_chat);
    pretty_button("View Topics",    280, WINDOW_H - 60, 200, 45, hover_topics, icon_home);
    pretty_button("Exit",           500, WINDOW_H - 60, 200, 45, hover_exit, icon_settings);

    if(mouse_clicked(LEFT_BUTTON) && hover_chat)    app_state = CHAT;
    if(mouse_clicked(LEFT_BUTTON) && hover_topics)  app_state = TOPICS;
    if(mouse_clicked(LEFT_BUTTON) && hover_exit)    close_all_windows();

    if(key_typed(ESCAPE_KEY)) app_state = HOME;
}

// ---------- QUIZ ----------
void run_quiz_for_topic(int topic_idx)
{
    int total = questions_count[topic_idx];
    int score = 0;

    for (int q = 0; q < total; ++q)
    {
        quizzes[topic_idx][q].user_answer = -1;
        bool answered = false;

        while (!answered && !window_close_requested(WINDOW_TITLE))
        {
            process_events();
            clear_screen(current_theme.bg);

            draw_title("Quiz — " + topics[topic_idx].name);
            draw_text(quizzes[topic_idx][q].question, current_theme.text, 40, 120);

            int y = 180;
            for (int i = 0; i < 4; i++)
            {
                draw_text(string(1, 'A' + i) + ") " + quizzes[topic_idx][q].options[i],
                          current_theme.text_sub, 60, y);
                y += 40;
            }

            refresh_screen(60);

            if (key_typed(A_KEY)) { quizzes[topic_idx][q].user_answer = 0; answered = true; }
            if (key_typed(B_KEY)) { quizzes[topic_idx][q].user_answer = 1; answered = true; }
            if (key_typed(C_KEY)) { quizzes[topic_idx][q].user_answer = 2; answered = true; }
            if (key_typed(D_KEY)) { quizzes[topic_idx][q].user_answer = 3; answered = true; }
            if (key_typed(ESCAPE_KEY)) return;
        }

        if (quizzes[topic_idx][q].user_answer == quizzes[topic_idx][q].correct_option)
            score++;
    }

    clear_screen(current_theme.bg);
    draw_title("Assessment Complete");
    draw_text("Score: " + to_string(score) + "/" + to_string(total), current_theme.gold, 50, 180);
    refresh_screen(60);
    delay(2000);

    app_state = TOPICS;
}
