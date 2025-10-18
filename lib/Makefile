# コンパイラ設定
CXX := g++
CXXFLAGS := -std=c++17 -Wall -I../include
AR := ar
ARFLAGS := rcs
ifeq ($(OS),Windows_NT)
    LIBS := -lsqlite3
else
    LIBS := -lsqlite3 -ldl -lpthread
endif

SRC := Database.cpp Statement.cpp Row.cpp
OBJ := $(SRC:.cpp=.o)
TARGET := libsqlitewrapper.a

all: $(TARGET)

$(TARGET): $(OBJ)
	$(AR) $(ARFLAGS) $@ $^

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(OBJ) $(TARGET)