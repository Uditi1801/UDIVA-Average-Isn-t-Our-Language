#include "globals.h"
#include "save.h"
#include <fstream>
using namespace std;

void save_progress()
{
    ofstream out("save.txt");
    if (!out.is_open()) return;

    // basic stats
    out << stats.xp << " " << stats.sessions << " " << stats.topics_completed << "\n";

    // topic statuses
    for (int i = 0; i < NUM_TOPICS; ++i)
    {
        out << topics[i].status << " ";
    }
    out << "\n";

    // remember current topic + state
    out << current_topic << " " << (int)app_state << "\n";
}

void load_progress()
{
    ifstream in("save.txt");
    if (!in.is_open()) return;

    int state_int = 0;

    in >> stats.xp >> stats.sessions >> stats.topics_completed;

    for (int i = 0; i < NUM_TOPICS; ++i)
    {
        in >> topics[i].status;
    }

    in >> current_topic >> state_int;

    if (state_int >= HOME && state_int <= LEARNING)
        app_state = (AppState)state_int;
    else
        app_state = HOME;
}
