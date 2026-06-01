CXX = g++

CXXFLAGS = -std=c++17 -Wall -I/usr/local/include/antlr4-runtime -I./generated_parser

LDFLAGS = -lantlr4-runtime -lpthread

SRCS = main.cpp \
       $(wildcard generated_parser/*.cpp)

OBJS = $(SRCS:.cpp=.o)

TARGET = compiler

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $^ $(LDFLAGS)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET)

.PHONY: all clean
