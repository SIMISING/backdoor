#ifndef BUILDER_HPP
#define BUILDER_HPP

#include <string>

class AgentBuilder {
public:
    static bool generate_agent_binary(const std::string& cmd_line);
};

#endif