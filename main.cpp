#include <fstream>
#include "antlr4-runtime.h"
#include "MicroCLexer.h"
#include "MicroCParser.h"
#include <vector>
#include <cmath>
#include <string>
#include <cstdio>

//struct for symbol inside symbol table stored in vector
struct Symbol {
	std::string name;
	std::string type;
	unsigned int address;
	std::string stringValue;
};

//intermediate step for AST used to organize information
struct ExpressionNode {
	std::string kind; //lit, var, ...
	std::string type; //int, float, ...
	std::string value; //text or var
	std::string operation; //+, -, /, ...

	ExpressionNode* left = nullptr;
	ExpressionNode* right = nullptr;
};

struct Statement {
	std::string kind; //kind of statement
	MicroCParser::IdentContext* ident = nullptr; //destintation/identifier
	MicroCParser::ExprContext* expr = nullptr; //expression
	ExpressionNode* builtExpression = nullptr;
};

struct IRInstr {
	std::string operation;
	std::string type;
	std::string destination;
	std::string operand1;
	std::string operand2;
};

struct TempMapping {
	std::string temp;
	std::string riscVreg;
};

//function declarations
ExpressionNode* treeHelper(MicroCParser::ExprContext* statement);

//global table variables
std::vector<Symbol> SYMBOLTABLE;
std::vector<Statement> STATEMENTTABLE;
std::vector<IRInstr> IR;
std::vector<TempMapping> MAPPING;

int treg;
int freg;

ExpressionNode* primaryHelper(MicroCParser::PrimaryContext* primary)
{
	//expr = nothing new
	if(primary->expr() != nullptr)
	{
		return(treeHelper(primary->expr()));
	}

	ExpressionNode* currentNode = new ExpressionNode;

	//ident
	if(primary->ident() != nullptr) {
		currentNode->value = primary->ident()->getText();
		currentNode->kind = "var";

		for(int i=0; i < SYMBOLTABLE.size(); i++)
		{
			if(SYMBOLTABLE[i].name == currentNode->value)
			{
				currentNode->type = SYMBOLTABLE[i].type;
				break;
			}
		}
	}
	//unaryminus_expr
	else if(primary->unaryminus_expr() != nullptr) {
		currentNode->kind = "negate";
		currentNode->operation = "-";
		currentNode->left = treeHelper(primary->unaryminus_expr()->expr());
		currentNode->type = currentNode->left->type;
	}
	//int lit
	else if(primary->INT_LITERAL() != nullptr) {
		currentNode->kind = "lit";
		currentNode->type = "int";
		currentNode->value = primary->INT_LITERAL()->getText();
	}
	//float lit
	else if(primary->FLOAT_LITERAL() != nullptr) {
		currentNode->kind = "lit";
		currentNode->type = "float";
		currentNode->value = primary->FLOAT_LITERAL()->getText();
	}

	return(currentNode);
}

ExpressionNode* termHelper(MicroCParser::TermContext* term)
{
	//two cases: mulop and no mulop
	if(term->mulop() != nullptr)
	{
		ExpressionNode* currentNode = new ExpressionNode;
		currentNode->left = termHelper(term->term());
		currentNode->operation = term->mulop()->getText();
		currentNode->right = primaryHelper(term->primary());
		currentNode->kind = "binary";
		currentNode->type = currentNode->left->type;
		return(currentNode);
	}
	else
	{
		return(primaryHelper(term->primary()));
	}
}

ExpressionNode* treeHelper(MicroCParser::ExprContext* statement)
{
	//has addop
	if((statement->addop()) != nullptr)
	{
		ExpressionNode* currentNode = new ExpressionNode;

		currentNode->left = treeHelper(statement->expr());
		currentNode->operation = statement->addop()->getText();
		currentNode->right = termHelper(statement->term());
		currentNode->kind = "binary";
		currentNode->type = currentNode->left->type;

		return(currentNode);
	}
	//no addop
	else
	{
		return(termHelper(statement->term()));
	}
}

void buildAST()
{
	//go through statement table
	for(int i = 0; i < STATEMENTTABLE.size(); i++)
	{
		//skip when expression is blank (read statements, ...)
		if(STATEMENTTABLE[i].expr != nullptr)
		{
			STATEMENTTABLE[i].builtExpression = treeHelper(STATEMENTTABLE[i].expr);
		}
	}
}

std::string examineExpression(ExpressionNode* expression, int &t)
{
	IRInstr i;
	std::string tempName;

	if(expression->kind == "lit" || expression->kind == "var")
	{
		return(expression->value);
	}

	tempName = "$temp" + std::to_string(t++);
	i.destination = tempName;

	if(expression->kind == "binary")
	{
		i.operand1 = examineExpression(expression->left, t);
		i.operand2 = examineExpression(expression->right, t);
		i.operation = expression->operation;
		i.type = expression->type;
	}
	if(expression->kind == "negate")
	{
		i.operand1 = examineExpression(expression->left, t);
		i.operand2 = "";
		i.operation = "negate";
		i.type = expression->type;
	}

	IR.push_back({i.operation, i.type, i.destination, i.operand1, i.operand2});
	return(tempName);
}

std::string storeType(std::string operand, std::string type, std::string &registerName)
{
	std::string assembly = "";
	std::string addressRegister = "";
	std::string addressText = "";

	for(int i = 0; i < MAPPING.size(); i++)
	{
		if(MAPPING[i].temp == operand)
		{
			registerName = MAPPING[i].riscVreg;
			return(assembly);
		}
	}
	for(int j = 0; j < SYMBOLTABLE.size(); j++)
	{
		if(SYMBOLTABLE[j].name == operand)
		{
			addressRegister = "t" + std::to_string(treg++);
			addressText = std::to_string(SYMBOLTABLE[j].address);
			if(type == "int")
			{
				assembly = "LA " + addressRegister + ", " + addressText + "\n" + "LW " + registerName + ", 0("
				+ addressRegister + ")\n";
			}
			if(type == "float")
			{
				assembly = "LA " + addressRegister + ", " + addressText + "\n" + "FLW " + registerName + ", 0("
				+ addressRegister + ")\n";
			}

			return(assembly);
		}
	}
	if(type == "int")
	{
		assembly = "LI " + registerName + ", " + operand + "\n";
	}
	else if(type == "float")
	{
		assembly = "FIMM.S " + registerName + ", " + operand + "\n";
	}
	return(assembly);
}

std::string printText(int i, std::string opp, FILE* outputFile, int type)
{
	std::string tempName1;
	std::string tempName2;
	std::string tempNameD;
	//integer
	if(type == 1)
	{
		tempName1 = "t" + std::to_string(treg);
		tempName2 = "t" + std::to_string(treg+1);
		tempNameD = "t" + std::to_string(treg+2);

		treg += 3;
	}
	else
	{
		tempName1 = "f" + std::to_string(freg);
		tempName2 = "f" + std::to_string(freg+1);
		tempNameD = "f" + std::to_string(freg+2);

		freg += 3;
	}

	std::string store1 = storeType(IR[i].operand1, IR[i].type, tempName1);
	std::string store2 = storeType(IR[i].operand2, IR[i].type, tempName2);

	fprintf(outputFile, "%s", store1.c_str());
	fprintf(outputFile, "%s", store2.c_str());
	fprintf(outputFile, "%s %s, %s, %s\n", opp.c_str(), tempNameD.c_str(), tempName1.c_str(), tempName2.c_str());

	return(tempNameD);
}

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
			SYMBOLTABLE.push_back({name, type, address, stringValue});
			
			//move on to next declaration
			declarations = declarations->decls();
			varDeclaration = declarations->var_decl();
			strDeclaration = declarations->str_decl();
		}
		//END OF SYMBOL TABLE CREATION
		//BEGIN AST

		auto* statements = tree->function()->statements();

		std::string statementKind;
		MicroCParser::IdentContext* identifier = nullptr; //destintation/identifier
		MicroCParser::ExprContext* expression = nullptr; //expression

		while((statements) != nullptr)
		{
			auto* statement = statements->statement();
			if(statement == nullptr)
			{
				break;
			}

			auto* base = statement->base_stmt();

			//check if empty
			if(base == nullptr)
			{
				break;
			}

			//check what type of statement
			//assignment
			if(base->assign_stmt() != nullptr)
			{
				statementKind = "assignment";
				identifier = base->assign_stmt()->ident();
				expression = base->assign_stmt()->expr();
			}
			//read
			else if(base->read_stmt() != nullptr)
			{
				statementKind = "read";
				identifier = base->read_stmt()->ident();
				expression = NULL;
			}
			//print
			else if(base->print_stmt() != nullptr)
			{
				statementKind = "print";
				identifier = NULL;
				expression = base->print_stmt()->expr();
			}
			//return
			else if(base->return_stmt() != nullptr)
			{
				statementKind = "return";
				identifier = NULL;
				expression = base->return_stmt()->expr();
			}

			//store values in statement table
			STATEMENTTABLE.push_back({statementKind, identifier, expression});

			//next statement
			statements = statements->statements();
		}

		//after collecting info, build AST
		buildAST();
		//END AST

		//BEGIN IR

		std::string operand;
		int t=0; //temporary counter
		treg = 0;
		freg = 0;
		std::string riscVdest;

		for(int i=0; i < STATEMENTTABLE.size(); i++)
		{
			IRInstr newIR;

			if(STATEMENTTABLE[i].kind == "read")
			{
				newIR.destination = STATEMENTTABLE[i].ident->getText();
				newIR.operation = "read";
				for(int j=0; j < SYMBOLTABLE.size(); j++)
				{
					if(SYMBOLTABLE[j].name == newIR.destination)
					{
						newIR.type = SYMBOLTABLE[j].type;
						break;
					}
				}
				IR.push_back({newIR.operation, newIR.type, newIR.destination, newIR.operand1, newIR.operand2});
			}
			//go through expression
			else if((STATEMENTTABLE[i].builtExpression != nullptr))
			{
				operand = examineExpression(STATEMENTTABLE[i].builtExpression, t);
				if(STATEMENTTABLE[i].kind == "assignment")
				{
					newIR.operation = "copy";
					newIR.destination = STATEMENTTABLE[i].ident->getText();
					newIR.operand1 = operand;
					for(int j=0; j < SYMBOLTABLE.size(); j++)
					{
						if(SYMBOLTABLE[j].name == newIR.destination)
						{
							newIR.type = SYMBOLTABLE[j].type;
							break;
						}
					}
				}

				else if(STATEMENTTABLE[i].kind == "print")
				{
					newIR.operation = "print";
					newIR.operand1 = operand;
					newIR.type = STATEMENTTABLE[i].builtExpression->type;
			
				}
				else if(STATEMENTTABLE[i].kind == "return")
				{
					newIR.operation = "return";
					newIR.operand1 = operand;
					newIR.type = STATEMENTTABLE[i].builtExpression->type;
				}
				IR.push_back({newIR.operation, newIR.type, newIR.destination, newIR.operand1, newIR.operand2});
			}
		}
		//END IR

		//BEGIN RISC-V
		FILE* outputFile = fopen(argv[2], "w");

		if(outputFile == nullptr)
		{
			return(1);
		}
		//.text

		fprintf(outputFile, ".section .text\n");
		for(int i=0; i < IR.size(); i++)
		{
			//CHECK RETURN FIRST
			if(IR[i].operation == "return")
			{
				fprintf(outputFile, "HALT\n");
				break;
			}

			//get operation

			//NUMERICAL
			std::string sourceReg = "";
			std::string sourceText = "";
            std::string instruction = "";
            if(IR[i].type == "float" || IR[i].type == "int")
            {
				std::string operation = "";
				if(IR[i].operation == "+")
				{
					operation = "ADD";
				}
				else if(IR[i].operation == "-")
				{
					operation = "SUB";
				}
				else if(IR[i].operation == "*")
				{
					operation = "MUL";
				}
				else if(IR[i].operation == "/")
				{
					operation = "DIV";
				}
                if(operation == "ADD" || operation == "SUB" || operation == "MUL" || operation == "DIV")
                {
                    if(IR[i].type == "float")
                    {
                        operation = "F" + operation + ".S";
                        riscVdest = printText(i, operation, outputFile, 0);
                    }
                    else if(IR[i].type == "int")
                    {
                        riscVdest = printText(i, operation, outputFile, 1);
                    }
                    //mapping
                    MAPPING.push_back({IR[i].destination, riscVdest});
                }
                else if(IR[i].operation == "copy" || IR[i].operation == "negate" || IR[i].operation == "print" || IR[i].operation == "read")
                {
                    //source val register
                    if(IR[i].type == "int")
                    {
                        sourceReg = "t" + std::to_string(treg++);
                    }
                    else if(IR[i].type == "float")
                    {
                        sourceReg = "f" + std::to_string(freg++);
                    }

                    if(IR[i].operation != "read")
                    {
                        sourceText = storeType(IR[i].operand1, IR[i].type, sourceReg);
                        fprintf(outputFile, "%s", sourceText.c_str());
                    }

                    if(IR[i].operation == "copy" || IR[i].operation == "read")
                    {
                        if(IR[i].operation == "read")
                        {
                            instruction = IR[i].type == "float" ? "GETF" : "GETI";
                            fprintf(outputFile, "%s %s\n", instruction.c_str(), sourceReg.c_str());
                        }
                        for(int k = 0; k < SYMBOLTABLE.size(); k++)
                        {
                            if(SYMBOLTABLE[k].name == IR[i].destination)
                            {
                                riscVdest = "t" + std::to_string(treg++);

                                //print vals
                                fprintf(outputFile, "LA %s, 0x%x\n", riscVdest.c_str(), SYMBOLTABLE[k].address);
                                instruction = IR[i].type == "float" ? "FSW" : "SW";
                                fprintf(outputFile, "%s %s, 0(%s)\n", instruction.c_str(), sourceReg.c_str(), riscVdest.c_str());
                                break;
                            }
                        }
                    }
                    else if(IR[i].operation == "negate")
                    {
                        if(IR[i].type == "int")
                        {
                            riscVdest = "t" + std::to_string(treg++);
                            fprintf(outputFile, "SUB %s, x0, %s\n", riscVdest.c_str(), sourceReg.c_str());
                            MAPPING.push_back({IR[i].destination, riscVdest});
                        }
                        else
                        {
                            std::string minusOneReg = "f" + std::to_string(freg++);
                            riscVdest = "f" + std::to_string(freg++);
                            fprintf(outputFile, "FIMM.S %s, -1.0\n", minusOneReg.c_str());
                            fprintf(outputFile, "FMUL.S %s, %s, %s\n", riscVdest.c_str(), sourceReg.c_str(), minusOneReg.c_str());

                            MAPPING.push_back({IR[i].destination, riscVdest});
                        }
                    }
                    else if(IR[i].operation == "print")
                    {
                        instruction = IR[i].type == "float" ? "PUTF" : "PUTI";
                        fprintf(outputFile, "%s %s\n", instruction.c_str(), sourceReg.c_str());
                    }
                }
            }

			//STRING PRINT
			else if(IR[i].type == "string" && IR[i].operation == "print")
			{
				for(int k = 0; k < SYMBOLTABLE.size(); k++)
                {
                    if(SYMBOLTABLE[k].name == IR[i].operand1)
                    {
                    	riscVdest = "t" + std::to_string(treg++);
						fprintf(outputFile, "LA %s, 0x%x\n", riscVdest.c_str(), SYMBOLTABLE[k].address);
						fprintf(outputFile, "PUTS %s\n", riscVdest.c_str());
						break;
                    }
                }
			}
		}

		fprintf(outputFile, "HALT\n");

		//.string
		fprintf(outputFile, ".section .strings\n");
		for(int i=0; i < SYMBOLTABLE.size(); i++)
		{
			if(SYMBOLTABLE[i].type == "string")
			{
				fprintf(outputFile, "0x%x %s\n", SYMBOLTABLE[i].address, SYMBOLTABLE[i].stringValue.c_str());
			}
		}

		fclose(outputFile);
		//END RISC-V

		//END OF MILESTONE 2
	}
	return 0;
}