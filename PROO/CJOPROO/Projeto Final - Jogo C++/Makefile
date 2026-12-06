CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -Isrc
LDFLAGS = -lraylib -lGL -lm -lpthread -ldl -lrt -lX11

SRCS = src/main.cpp \
       src/Entidade.cpp \
       src/Coletor.cpp \
       src/MemoryLeak.cpp \
       src/PonteiroNulo.cpp \
       src/Jogo.cpp

OBJS = $(SRCS:.cpp=.o)
TARGET = cyber_gc

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(OBJS) -o $(TARGET) $(LDFLAGS)

src/%.o: src/%.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET)

.PHONY: all clean