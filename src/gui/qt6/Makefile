CXX = g++
QT6_INC = /usr/include/x86_64-linux-gnu/qt6
CXXFLAGS = -std=c++20 -I$(QT6_INC) -fPIC -I../../backend/
LDFLAGS = -lQt6Widgets -lQt6Core -lQt6Gui -la1_maze

TARGET = test_qt_window
SRC = main.cpp

all: $(TARGET)

$(TARGET): $(SRC)
	$(CXX) $(CXXFLAGS) $^ -o $@ -L../../backend/ $(LDFLAGS)

clean:
	rm -f $(TARGET)

.PHONY: all clean
