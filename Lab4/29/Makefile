OBJECTS = lex.yy.o emitter.o symbol.o error.o main.o stack.o calculator.tab.o
SOURCES = lex.yy.c emitter.c symbol.c  error.c main.c stack.c calculator.tab.c
EXE = infix2postfix
CFLAGS += -Wall -g

$(EXE):	$(OBJECTS)
	gcc $(CFLAGS) -o $(EXE) $(OBJECTS)
	
calculator.tab.c calculator.tab.h: calculator.y
	bison -d calculator.y
	
calculator.tab.o:	calculator.tab.c calculator.tab.h
	gcc $(CFLAGS) -c calculator.tab.c

lex.yy.c: lex.l
	flex lex.l

lex.yy.o:	lex.yy.c global.h
	gcc $(CFLAGS) -c lex.yy.c

main.o: 	main.c global.h
	gcc $(CFLAGS) -c main.c

emitter.o: 	emitter.c global.h
	gcc $(CFLAGS) -c emitter.c

symbol.o: 	symbol.c global.h
	gcc $(CFLAGS) -c symbol.c

error.o: 	error.c global.h
	gcc $(CFLAGS) -c error.c
	
stack.o: 	stack.c global.h
	gcc $(CFLAGS) -c stack.c

clean: 
	rm -f $(EXE) $(OBJECTS) 29.tar.gz 29.zip *~

archives: clean
	cd ..; rm 29.tar 29.zip 29/29.tar 29/29.zip; tar -cvf 29.tar 29; gzip -9 29.tar; zip -r 29.zip 29; mv 29.zip 29/29.zip; mv 29.tar.gz 29/29.tar.gz
