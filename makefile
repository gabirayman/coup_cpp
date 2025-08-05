# gabi.rayman@gmail.com
CXX=clang++
CXXFLAGS=-std=c++2a -Wall -Wextra
LDFLAGS=-lsfml-graphics -lsfml-window -lsfml-system

Main: main.o Game.o Player.o Spy.o Merchant.o Judge.o Governor.o General.o Baron.o
	$(CXX) $(CXXFLAGS) $^ -o Main
	./Main
test: test.o Game.o Player.o Spy.o Merchant.o Judge.o Governor.o General.o Baron.o
	$(CXX) $(CXXFLAGS) $^ -o Test
	./Test
gui: main_gui.o Game.o Player.o Spy.o Merchant.o Judge.o Governor.o General.o Baron.o
	$(CXX) $(CXXFLAGS) $^ -o GUI $(LDFLAGS)
	./GUI
main.o: main.cpp Game.hpp Player.hpp Spy.hpp Merchant.hpp Judge.hpp Governor.hpp General.hpp Baron.hpp
	$(CXX) $(CXXFLAGS) -c main.cpp

Game.o: Game.cpp Game.hpp Player.hpp
	$(CXX) $(CXXFLAGS) -c Game.cpp

Player.o: Player.cpp Player.hpp Game.hpp
	$(CXX) $(CXXFLAGS) -c Player.cpp

Spy.o: Spy.cpp Spy.hpp Player.hpp
	$(CXX) $(CXXFLAGS) -c Spy.cpp

Merchant.o: Merchant.cpp Merchant.hpp Player.hpp
	$(CXX) $(CXXFLAGS) -c Merchant.cpp

Judge.o: Judge.cpp Judge.hpp Player.hpp
	$(CXX) $(CXXFLAGS) -c Judge.cpp

Governor.o: Governor.cpp Governor.hpp Player.hpp Game.hpp
	$(CXX) $(CXXFLAGS) -c Governor.cpp

General.o: General.cpp General.hpp Player.hpp Game.hpp
	$(CXX) $(CXXFLAGS) -c General.cpp

Baron.o: Baron.cpp Baron.hpp Player.hpp Game.hpp
	$(CXX) $(CXXFLAGS) -c Baron.cpp

valgrind: test
	valgrind ./test

clean:
	rm -f *.o Main Test GUI