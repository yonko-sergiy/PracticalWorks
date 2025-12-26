
CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2

TARGET = PaymentApp
SRC = main.cpp Payment.cpp PaymentUtils.cpp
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

