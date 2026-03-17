OBJECTS = main.o symbol.o error.o calculator.tab.o syntax_tree.o lex.yy.o StackMachine.o
SOURCES = symbol.cpp error.cpp main.cpp calculator.tab.cpp syntax_tree.cpp lex.yy.c  StackMachine.cpp

EXE = infix2postfix
CPPFLAGS = -g -Wall

$(EXE):	$(OBJECTS)
	g++ $(CFLAGS) -o $(EXE) $(OBJECTS)

StackMachine.o: StackMachine.h global.h
	g++ $(CFLAGS) -c StackMachine.cpp
	
calculator.tab.c calculator.tab.h: calculator.y
	bison -d calculator.ypp
	
calculator.tab.o:	calculator.tab.cpp calculator.tab.hpp
	g++ $(CFLAGS) -c calculator.tab.cpp

lex.yy.c: lex.l
	flex lex.l

lex.yy.o:	lex.yy.c global.h
	g++ $(CFLAGS) -c lex.yy.c

syntax_tree.o:	syntax_tree.cpp global.h
	g++ $(CFLAGS) -c syntax_tree.cpp

symbol.o: 	symbol.cpp global.h
	g++ $(CFLAGS) -c symbol.cpp

error.o: 	error.cpp global.h
	g++ $(CFLAGS) -c error.cpp
	
main.o: 	main.cpp global.h
	g++ $(CFLAGS) -c main.cpp

clean: 
	rm -f $(EXE) $(OBJECTS) 29.tar.gz 29.zip stacktest *~

archives: clean
	cd ..; rm 29.tar 29.zip 29/29.tar 29/29.zip; tar -cvf 29.tar 29; gzip -9 29.tar; zip -r 29.zip 29; mv 29.zip 29/29.zip; mv 29.tar.gz 29/29.tar.gz
