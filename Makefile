clean:
	/bin/rm -rf compiler
	/bin/rm -rf MicroC.interp
	/bin/rm -rf MicroC.tokens
	/bin/rm -rf MicroCBaseListener.cpp MicroCBaseListener.h
	/bin/rm -rf MicroCLexer.cpp MicroCLexer.h MicroCLexer.interp
	/bin/rm -rf MicroCParser.cpp MicroCParser.h

#autograder version attempt
# compiler:
# 	antlr -Dlanguage=Cpp MicroC.g4
# 	g++ -std=c++20 -Iantlr4-runtime main.cpp MicroCLexer.cpp MicroCParser.cpp MicroCListener.cpp MicroCBaseListener.cpp \
# 	-lantlr4-runtime -o compiler

#this version works on mine
compiler:
	g++ -std=c++20 -I"/mnt/c/Users/Chel Drew/Downloads/antlr-dist/headers" main.cpp MicroCLexer.cpp MicroCParser.cpp MicroCListener.cpp MicroCBaseListener.cpp \
	"/mnt/c/Users/Chel Drew/Downloads/antlr-dist/libs/linux/libantlr4-runtime.a" -o compiler

#I made this so I could test fast
test:
	mkdir -p outputedFiles
	./runme tests/test0.uC outputedFiles/test0.asm
	./runme tests/test1.uC outputedFiles/test1.asm
	./runme tests/test2.uC outputedFiles/test2.asm
	./runme tests/test3.uC outputedFiles/test3.asm
	./runme tests/test4.uC outputedFiles/test4.asm
	./runme tests/test5.uC outputedFiles/test5.asm
	./runme tests/test6.uC outputedFiles/test6.asm
	./runme tests/test7.uC outputedFiles/test7.asm
	./runme tests/test8.uC outputedFiles/test8.asm
	./runme tests/test9.uC outputedFiles/test9.asm
	./runme tests/test10.uC outputedFiles/test10.asm