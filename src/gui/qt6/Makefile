CXX = g++
QT6_INC = /usr/include/x86_64-linux-gnu/qt6
CXXFLAGS = -std=c++20 -I$(QT6_INC) -fPIC
LDFLAGS = -lQt6Widgets -lQt6Core -lQt6Gui

TARGET = test_qt_window
SRC = main.cpp

all: $(TARGET)

$(TARGET): $(SRC)
	$(CXX) $(CXXFLAGS) $^ -o $@ $(LDFLAGS)

clean:
	rm -f $(TARGET)

.PHONY: all clean
