OBJECTS = lexer.o emitter.o symbol.o error.o main.o stack.o calculator.tab.o
SOURCES = lexer.cpp emitter.cpp symbol.cpp error.cpp main.cpp stack.cpp calculator.tab.cpp
EXE = infix2postfix
CFLAGS += -g

$(EXE):	$(OBJECTS)
	g++ $(CFLAGS) -o $(EXE) $(OBJECTS)
	
calculator.tab.c calculator.tab.h: calculator.y
	bison -d calculator.ypp
	
calculator.tab.o:	calculator.tab.cpp calculator.tab.hpp
	g++ $(CFLAGS) -c calculator.tab.cpp

main.o: 	main.cpp global.h
	g++ $(CFLAGS) -c main.cpp

lexer.o: 	lexer.cpp global.h
	g++ $(CFLAGS) -c lexer.cpp


emitter.o: 	emitter.cpp global.h
	g++ $(CFLAGS) -c emitter.cpp

symbol.o: 	symbol.cpp global.h
	g++ $(CFLAGS) -c symbol.cpp

error.o: 	error.cpp global.h
	g++ $(CFLAGS) -c error.cpp
	
stack.o: 	stack.cpp global.h
	g++ $(CFLAGS) -c stack.cpp

clean: 
	rm -f $(EXE) $(OBJECTS) 29.tar.gz 29.zip *~

archives: clean
	cd ..; rm 29.tar 29.zip 29/29.tar 29/29.zip; tar -cvf 29.tar 29; gzip -9 29.tar; zip -r 29.zip 29; mv 29.zip 29/29.zip; mv 29.tar.gz 29/29.tar.gz
