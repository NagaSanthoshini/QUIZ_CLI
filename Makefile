CXX      = g++
CXXFLAGS = -std=c++17 -Wall -I./include -I./src
SRCS     = src/main.cpp src/User.cpp src/Admin.cpp src/Attempt.cpp src/Leaderboard.cpp
TARGET   = quiz_app

all: $(TARGET)
$(TARGET): $(SRCS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(SRCS)
clean:
	rm -f $(TARGET)
