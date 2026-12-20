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
basic:
	mkdir -p outputedFiles/basic
	./runme tests/basic/test0.uC outputedFiles/basic/test0.asm
	./runme tests/basic/test1.uC outputedFiles/basic/test1.asm
	./runme tests/basic/test2.uC outputedFiles/basic/test2.asm
	./runme tests/basic/test3.uC outputedFiles/basic/test3.asm
	./runme tests/basic/test4.uC outputedFiles/basic/test4.asm
	./runme tests/basic/test5.uC outputedFiles/basic/test5.asm
	./runme tests/basic/test6.uC outputedFiles/basic/test6.asm
	./runme tests/basic/test7.uC outputedFiles/basic/test7.asm
	./runme tests/basic/test8.uC outputedFiles/basic/test8.asm
	./runme tests/basic/test9.uC outputedFiles/basic/test9.asm
	./runme tests/basic/test10.uC outputedFiles/basic/test10.asm

control:
	mkdir -p outputedFiles/control-flow
	./runme tests/control-flow/test0.uC outputedFiles/control-flow/test0.asm
	./runme tests/control-flow/test1.uC outputedFiles/control-flow/test1.asm
	./runme tests/control-flow/test2.uC outputedFiles/control-flow/test2.asm
	./runme tests/control-flow/test3.uC outputedFiles/control-flow/test3.asm
	./runme tests/control-flow/test4.uC outputedFiles/control-flow/test4.asm
	./runme tests/control-flow/test5.uC outputedFiles/control-flow/test5.asm
	./runme tests/control-flow/test6.uC outputedFiles/control-flow/test6.asm
	./runme tests/control-flow/test7.uC outputedFiles/control-flow/test7.asm
	./runme tests/control-flow/test8.uC outputedFiles/control-flow/test8.asm

funcs:
	mkdir -p outputedFiles/funcs
	./runme tests/funcs/test0.uC outputedFiles/funcs/test0.asm
	./runme tests/funcs/test1.uC outputedFiles/funcs/test1.asm
	./runme tests/funcs/test2.uC outputedFiles/funcs/test2.asm
	./runme tests/funcs/test3.uC outputedFiles/funcs/test3.asm
	./runme tests/funcs/test4.uC outputedFiles/funcs/test4.asm
	./runme tests/funcs/test5.uC outputedFiles/funcs/test5.asm

test: basic control funcs