CXX = g++
CXXFLAGS = -std=c++11 -Wall -Wextra -Werror -I -pedantic

OBJS = Sokoban.o
LIB = Sokoban.a

all: Sokoban.a Sokoban

Sokoban: main.o $(LIB)
	$(CXX) $(CXXFLAGS) -o Sokoban main.o $(LIB) -lsfml-graphics -lsfml-window -lsfml-system

$(LIB): $(OBJS)
	ar rcs $(LIB) $(OBJS)

clean:
	rm -f *.o Sokoban Sokoban.a

lint:
	clang-tidy *.cpp -- -I.