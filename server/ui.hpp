#ifndef SERVER_UI_HPP
#define SERVER_UI_HPP

#include "network.hpp"
#include <mutex>
#include <vector>

class C2UI {
public:
    static void print_logo();
    static void render_dashboard(const std::vector<AgentSession>& sessions);
    static std::mutex& get_print_mutex();
    static void show_lobby_help();
    static void show_session_help();
};

#endif