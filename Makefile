CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -I. -pthread
LDLIBS = -lssl -lcrypto -lX11

SERVER_TARGET = c2_server
AGENT_TARGET = c2_agent

SERVER_SRCS = server/main_server.cpp \
              server/network.cpp \
              server/ui.cpp \
              server/builder.cpp

AGENT_SRCS = agent/main_agent.cpp \
             agent/commands.cpp

all: $(SERVER_TARGET) $(AGENT_TARGET)

$(SERVER_TARGET): $(SERVER_SRCS)
	$(CXX) $(CXXFLAGS) $^ -o $@ $(LDLIBS)

$(AGENT_TARGET): $(AGENT_SRCS)
	$(CXX) $(CXXFLAGS) $^ -o $@ $(LDLIBS)

clean:
	rm -f $(SERVER_TARGET) $(AGENT_TARGET)