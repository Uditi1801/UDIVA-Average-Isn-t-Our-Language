#include <string>
#include <cstdio>
using namespace std;

string get_ai_reply(const string &input)
{
    string command = "python3 ai_chatbot.py \"" + input + "\"";
    FILE *pipe = popen(command.c_str(), "r");

    if (!pipe)
        return "⚠ AI system unavailable.";

    char buffer[256];
    string result;

    while (fgets(buffer, sizeof(buffer), pipe))
        result += buffer;

    pclose(pipe);

    // cleanup last newline
    if (!result.empty() && result.back() == '\n')
        result.pop_back();

    return result.empty() ? "⚠ No response." : result;
}
