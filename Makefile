TARGET = lab3_tests
CC = g++
CFLAGS = -Wall -std=c++11 -I. -I/usr/include/UnitTest++

ALPHA_SRC = modeAlphaCipher/modAlphaCipher.cpp
BETA_SRC  = modeBetaCipher/RouteCipher.cpp

DOXYFILE = Doxyfile
DOC_HTML_DIR = html
DOC_LATEX_DIR = latex

all: $(TARGET)

$(TARGET): main.o $(ALPHA_SRC:.cpp=.o) $(BETA_SRC:.cpp=.o)
	$(CC) $(CFLAGS) -o $(TARGET) main.o $(ALPHA_SRC:.cpp=.o) $(BETA_SRC:.cpp=.o) -lUnitTest++

main.o: main.cpp modeAlphaCipher/modAlphaCipher.h modeBetaCipher/RouteCipher.h cipher_error.h
	$(CC) $(CFLAGS) -c main.cpp

modeAlphaCipher/%.o: modeAlphaCipher/%.cpp modeAlphaCipher/%.h cipher_error.h
	$(CC) $(CFLAGS) -c $< -o $@

modeBetaCipher/%.o: modeBetaCipher/%.cpp modeBetaCipher/%.h cipher_error.h
	$(CC) $(CFLAGS) -c $< -o $@

docs: $(DOXYFILE)
	doxygen $(DOXYFILE)

pdf: docs
	cd $(DOC_LATEX_DIR) && make

clean_docs:
	rm -rf $(DOC_HTML_DIR) $(DOC_LATEX_DIR)

clean: clean_docs
	rm -f *.o modeAlphaCipher/*.o modeBetaCipher/*.o $(TARGET)
