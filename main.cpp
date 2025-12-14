#include "splashkit.h"
#include "globals.h"
#include "ui.h"
#include "themes.h"
#include "save.h"


int main()
{
    open_window(WINDOW_TITLE, WINDOW_W, WINDOW_H);

    load_icons();
    load_progress();
    apply_theme_for_topic(current_topic);

    while (!window_close_requested(WINDOW_TITLE))
    {
        process_events();
        apply_theme_for_topic(current_topic);

        switch(app_state)
        {
            case HOME:       draw_home(); break;
            case TOPICS:     screen_topics(); break;
            case CHAT:       open_chat(); break;
            case QUIZ:       run_quiz_for_topic(current_topic); app_state = TOPICS; break;
            case DASHBOARD:  screen_dashboard(); break;
            case LEARNING:   screen_learning(); break;
        }

        refresh_screen(60);
    }

    save_progress();
    return 0;
}
