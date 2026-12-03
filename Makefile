CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -g -Iinclude
GTKFLAGS = $(shell pkg-config --cflags gtkmm-4.0)
GTKLIBS = $(shell pkg-config --libs gtkmm-4.0)

TARGET_CLI = rommsc
TARGET_GUI = romms_gui

CLI_SRCS = src/main.cpp src/lexer.cpp src/parser.cpp
CLI_OBJS = $(CLI_SRCS:.cpp=.o)

GUI_SRCS = src/gui.cpp src/lexer.cpp src/parser.cpp
GUI_OBJS = src/gui.o src/lexer_gui.o src/parser_gui.o

all: $(TARGET_CLI) $(TARGET_GUI)

$(TARGET_CLI): $(CLI_OBJS)
	$(CXX) $(CXXFLAGS) -o $(TARGET_CLI) $(CLI_OBJS)

src/%.o: src/%.cpp include/lexer.hpp include/parser.hpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(TARGET_GUI): $(GUI_OBJS)
	$(CXX) $(CXXFLAGS) $(GTKFLAGS) -o $(TARGET_GUI) $(GUI_OBJS) $(GTKLIBS)

src/gui.o: src/gui.cpp include/lexer.hpp include/parser.hpp
	$(CXX) $(CXXFLAGS) $(GTKFLAGS) -c src/gui.cpp -o src/gui.o

src/lexer_gui.o: src/lexer.cpp include/lexer.hpp
	$(CXX) $(CXXFLAGS) -c src/lexer.cpp -o src/lexer_gui.o

src/parser_gui.o: src/parser.cpp include/parser.hpp include/lexer.hpp
	$(CXX) $(CXXFLAGS) -c src/parser.cpp -o src/parser_gui.o

clean:
	rm -f src/*.o $(TARGET_CLI) $(TARGET_GUI)

.PHONY: all clean