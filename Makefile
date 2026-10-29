CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2
TARGET = table_cipher
OBJS = main.o TableCipher.o
all: $(TARGET)
$(TARGET): $(OBJS)
<TAB>$(CXX) $(CXXFLAGS) -o $@ $^
main.o: main.cpp TableCipher.h
<TAB>$(CXX) $(CXXFLAGS) -c main.cpp
TableCipher.o: TableCipher.cpp TableCipher.h
<TAB>$(CXX) $(CXXFLAGS) -c TableCipher.cpp

clean:
<TAB>rm -f $(OBJS) $(TARGET)
