#include <fstream>
#include "antlr4-runtime.h"
#include "MicroCLexer.h"
#include "MicroCParser.h"
#include <vector>
#include <cmath>
#include <string>

struct Symbol {
	std::string name;
	std::string type;
	unsigned int address;
	std::string stringValue;
};



int main(int argc, char **argv) {

	std::ifstream inputFile(argv[1]);

	antlr4::ANTLRInputStream input(inputFile);
	MicroCLexer lexer(&input);
	
	antlr4::CommonTokenStream tokens(&lexer);
	MicroCParser parser(&tokens);

	MicroCParser::ProgramContext* tree = parser.program(); //save parsing in a tree
	int errors;
	errors = parser.getNumberOfSyntaxErrors();

	if(errors != 0)
	{
		//decline
		//MILESTONE 1: std::ofstream(argv[2]) << "Not Accepted\n";

	}
	else{
		//accept
		//MILESTONE 1: std::ofstream(argv[2]) << "Accepted\n";

		//START MILESTONE 2:
		std::vector<Symbol> symbolTable; //create symbol table

		//CREATE THE SYMBOL TABLE
		auto* declarations = tree->decls();
		auto* varDeclaration = declarations->var_decl();
		auto* strDeclaration = declarations->str_decl();

		//address tracking
		unsigned int varAddress = 0x20000000;
		unsigned int strAddress = 0x10000000;

		//local declarations
		std::string name;
		std::string type;
		unsigned int address;
		std::string stringValue;

		while(declarations != nullptr)
		{
			//get values using ANTLR tree
			//check if empty
			if(varDeclaration == nullptr && strDeclaration == nullptr)
			{
				break;
			}

			//if variable declaration:
			if(varDeclaration != nullptr)
			{
				name = varDeclaration->ident()->getText();
				type = varDeclaration->base_type()->getText();
				address = varAddress;
				varAddress = varAddress + 4;
				stringValue = "";
			}
			//if string declaration:
			else if(strDeclaration != nullptr)
			{
				name = strDeclaration->ident()->getText();
				type = "string";
				stringValue = strDeclaration->STR_LITERAL()->getText();
				address = strAddress;
				//PERSONAL NOTE ADDRESS CALCULATION MIGHT BE WRONG ***
				strAddress = strAddress + 4*std::ceil((stringValue.size()-1)/4.0);
			}

			//put values in symbol table
			symbolTable.push_back({name, type, address, stringValue});
			
			//move on to next declaration
			declarations = declarations->decls();
			varDeclaration = declarations->var_decl();
			strDeclaration = declarations->str_decl();
		}
		//END OF SYMBOL TABLE CREATION

		//END OF MILESTONE 2
	}
	return 0;
}