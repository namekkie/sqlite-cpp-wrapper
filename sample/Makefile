# コンパイラ設定
CXX := g++
CXXFLAGS := -std=c++17 -Wall -I../include
LDFLAGS := -L../lib
LIBS := -lsqlitewrapper -lsqlite3
ifeq ($(OS),Windows_NT)
    EXE := sample.exe
else
    EXE := sample
    LIBS += -ldl -lpthread
endif

SRC := main.cpp
OBJ := $(SRC:.cpp=.o)

all: $(EXE)

$(EXE): $(OBJ)
	$(CXX) $(CXXFLAGS) -o $@ $^ $(LDFLAGS) $(LIBS)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(OBJ) $(EXE)