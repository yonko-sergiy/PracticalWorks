
CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2 -I./include -I./report
# LDFLAGS = $(shell pkg-config --libs sdl2)

TARGET = ReportApp 
SRC = main.cpp ./report/report.cpp ./report/reportUtils.cpp
OBJ = $(SRC:.cpp=.o)

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJ)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(OBJ) $(TARGET)
	rm -f file.*
