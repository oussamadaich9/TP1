CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra

SRCS = main.cpp Date.cpp Auteur.cpp Livre.cpp Lecteur.cpp Emprunt.cpp Bibliotheque.cpp
OBJS = $(SRCS:.cpp=.o)

TARGET = bibliotheque

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) $(OBJS) -o $(TARGET)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f *.o $(TARGET)
