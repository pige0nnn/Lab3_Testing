TARGET = lab3_tests
CC = g++
CFLAGS = -Wall -std=c++11 -I. -I/usr/include/UnitTest++

ALPHA_SRC = modeAlphaCipher/modAlphaCipher.cpp
BETA_SRC  = modeBetaCipher/RouteCipher.cpp

all: $(TARGET)

$(TARGET): main.o $(ALPHA_SRC:.cpp=.o) $(BETA_SRC:.cpp=.o)
	$(CC) $(CFLAGS) -o $(TARGET) main.o $(ALPHA_SRC:.cpp=.o) $(BETA_SRC:.cpp=.o) -lUnitTest++

main.o: main.cpp modeAlphaCipher/modAlphaCipher.h modeBetaCipher/RouteCipher.h cipher_error.h
	$(CC) $(CFLAGS) -c main.cpp

modeAlphaCipher/%.o: modeAlphaCipher/%.cpp modeAlphaCipher/%.h cipher_error.h
	$(CC) $(CFLAGS) -c $< -o $@

modeBetaCipher/%.o: modeBetaCipher/%.cpp modeBetaCipher/%.h cipher_error.h
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f *.o modeAlphaCipher/*.o modeBetaCipher/*.o $(TARGET)
