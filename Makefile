CXX = g++
CXXFLAGS = -Wall -Wextra -std=c++17 -I./src
LDFLAGS = -lraylib -lm -lpthread -ldl -lrt -lX11

BINDIR = build
TARGET = $(BINDIR)/program
SRCDIR = src
SRCS = main.cpp $(shell find $(SRCDIR) -name '*.cpp')

all: $(TARGET)

$(TARGET):
	@mkdir -p $(BINDIR)
	$(CXX) $(CXXFLAGS) $(SRCS) -o $@ $(LDFLAGS)

clean:
	rm -rf $(BINDIR)

.PHONY: all clean
