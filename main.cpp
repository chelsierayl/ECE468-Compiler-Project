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
	bool localCheck = false; //0 for not local 1 for local
	signed int stackOffset = 0;
};

//intermediate step for AST used to organize information
struct ExpressionNode {
	std::string kind; //lit, var, ...
	std::string type; //int, float, ...
	std::string value; //text or var
	std::string operation; //+, -, /, ...
	
	//milestone4: function argument storage
	std::vector<ExpressionNode*> arguments;

	ExpressionNode* left = nullptr;
	ExpressionNode* right = nullptr;
};

struct ConditionNode {
	MicroCParser::ExprContext* leftExpression;
	std::string comparisonOp;
	MicroCParser::ExprContext* rightExpression;

	ExpressionNode* builtLeftExpression = nullptr;
	ExpressionNode* builtRightExpression = nullptr;
};

struct Statement {
	std::string kind; //kind of statement
	MicroCParser::IdentContext* ident = nullptr; //destintation/identifier
	MicroCParser::ExprContext* expr = nullptr; //expression
	ExpressionNode* builtExpression = nullptr;
	//milestone 3 addition
	ConditionNode* condition = nullptr;
	std::vector<Statement> body; //if / while
	std::vector<Statement> elseBody; //else

	//calls grammer information added mile4
	MicroCParser::CallsContext* call = nullptr;
};

struct IRInstr {
	std::string operation;
	std::string type;
	std::string destination;
	std::string operand1;
	std::string operand2;
	
	//milestone3
	std::string comparison;

	//milestone4 add arguments for calls
	std::vector<std::string> arguments;
};

struct TempMapping {
	std::string temp;
	std::string riscVreg;
};

struct Function {
	std::string name;
	std::string returnT;
	std::vector<Statement> stmts;
	std::vector<Symbol> localVs;
	std::vector<Symbol> parameters;
};

//function declarations
ExpressionNode* treeHelper(MicroCParser::ExprContext* statement);

//global table variables
std::vector<Symbol> SYMBOLTABLE;
std::vector<Statement> STATEMENTTABLE;
std::vector<IRInstr> IR;
std::vector<TempMapping> MAPPING;
std::vector<Function> FUNCTIONSLIST;

int treg;
int freg;
int FUNCTIONI;

//I originally wrote this inside primaryHelper needed to reuse in buildAST so moved it out
ExpressionNode* callsHelper(MicroCParser::CallsContext* call)
{
	ExpressionNode* currentNode = new ExpressionNode; //new node to return
	
	currentNode->kind =  "call";
	currentNode->value = call->ident()->getText();
	//loop through functionslist and compare the name to value
	for(int i = 0; i < FUNCTIONSLIST.size(); i++)
	{
		//search for a match of name and type
		if(FUNCTIONSLIST[i].name == currentNode->value)
		{
			//store return type
			currentNode->type = FUNCTIONSLIST[i].returnT;
			break;
		}
	}
	//to collect each argument call treeHelper
	auto* argument = call->expressions();
	//no argument/done stop
	while(argument != nullptr)
	{
		currentNode->arguments.push_back(treeHelper(argument->expr()));
		argument = argument->expressions();
	}

	return(currentNode);
}

ExpressionNode* primaryHelper(MicroCParser::PrimaryContext* primary)
{
	//expr = nothing new
	if(primary->expr() != nullptr)
	{
		return(treeHelper(primary->expr()));
	}
	//function call
	if(primary->calls() != nullptr)
	{
		return callsHelper(primary->calls());
	}

	ExpressionNode* currentNode = new ExpressionNode;

	//ident
	if(primary->ident() != nullptr) {
		currentNode->value = primary->ident()->getText();
		currentNode->kind = "var";
		bool matched = false; //create a bool to track if the variable is found as a localV or parameter

		//first check for local variable match
		for(int j = 0; j < FUNCTIONSLIST[FUNCTIONI].localVs.size(); j++)
		{
			//search functin local variables
			if(FUNCTIONSLIST[FUNCTIONI].localVs[j].name == currentNode->value)
			{
				currentNode->type = FUNCTIONSLIST[FUNCTIONI].localVs[j].type;
				matched = true;
				break;
			}
		}
		//if not a local variable, check for parameter match
		if(matched == false)
		{
			for(int i = 0; i < FUNCTIONSLIST[FUNCTIONI].parameters.size(); i++)
			{
				//search symbol table
				if(FUNCTIONSLIST[FUNCTIONI].parameters[i].name == currentNode->value)
				{
					currentNode->type = FUNCTIONSLIST[FUNCTIONI].parameters[i].type;
					matched = true;
					break;
				}
			}
		}
		//if not local variable or parameter, track value
		if(matched == false)
		{
			for(int i=0; i < SYMBOLTABLE.size(); i++)
			{
				if(SYMBOLTABLE[i].name == currentNode->value)
				{
					currentNode->type = SYMBOLTABLE[i].type;
					matched = true;
					break;
				}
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

void buildAST(std::vector<Statement> &statements)
{
	//go through statement 
	for(int i = 0; i < statements.size(); i++)
	{
		//skip when expression is blank (read statements, ...)
		//instead of using global variable, switch to statements vector so that
		//it can work for nested statements
		if(statements[i].expr != nullptr)
		{
			statements[i].builtExpression = treeHelper(statements[i].expr);
		}
		//add this for milestone 4 calls
		else if(statements[i].call != nullptr)
		{
			//build expression for calls
			statements[i].builtExpression = callsHelper(statements[i].call);
		}
		//add this for milestone 3 conditions
		if(statements[i].condition != nullptr)
		{
			statements[i].condition->builtLeftExpression = treeHelper(statements[i].condition->leftExpression);
			statements[i].condition->builtRightExpression = treeHelper(statements[i].condition->rightExpression);

			//nested conditions
			buildAST(statements[i].body);
			buildAST(statements[i].elseBody);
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
	//check for function call
	if(expression->kind == "call")
	{
		i.operand1 = expression->value;
		i.operand2 = "";
		i.operation = "call";
		i.type = expression->type;

		//gen IR for each arg and store result op
		for(int j = 0; j < expression->arguments.size(); j++)
		{
			i.arguments.push_back(examineExpression(expression->arguments[j], t));
		}
	}

	IR.push_back({i});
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
	//check local
	for(int j = 0; j < FUNCTIONSLIST[FUNCTIONI].localVs.size(); j++)
	{
		//local variables
		if(FUNCTIONSLIST[FUNCTIONI].localVs[j].name == operand)
		{
			//get address
			addressText = std::to_string(FUNCTIONSLIST[FUNCTIONI].localVs[j].stackOffset);
			//write assembly
			if(type == "int")
			{
				assembly = "LW " + registerName + ", " + addressText + "(fp)\n";
			}
			if(type == "float")
			{
				assembly = "FLW " + registerName + ", " + addressText + "(fp)\n";
			}

			return(assembly);
		}
	}
	//check params. ik this could go in a function i just want to copy and paste from above and change the word though
	//it isn't used enough times for me to mess w it
		for(int j = 0; j < FUNCTIONSLIST[FUNCTIONI].parameters.size(); j++)
	{
		//local variables
		if(FUNCTIONSLIST[FUNCTIONI].parameters[j].name == operand)
		{
			//get address
			addressText = std::to_string(FUNCTIONSLIST[FUNCTIONI].parameters[j].stackOffset);
			//write assembly
			if(type == "int")
			{
				assembly = "LW " + registerName + ", " + addressText + "(fp)\n";
			}
			if(type == "float")
			{
				assembly = "FLW " + registerName + ", " + addressText + "(fp)\n";
			}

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

std::vector<Statement> bodyVector(MicroCParser::StatementsContext* statements)
{
	std::string kind; //kind of statement
	MicroCParser::IdentContext* ident = nullptr; //destintation/identifier
	MicroCParser::ExprContext* expr = nullptr; //expression
	ExpressionNode* builtExpression = nullptr;
	//milestone 3 addition
	ConditionNode* condition = nullptr;
	std::vector<Statement> body; //if / while
	std::vector<Statement> elseBody; //else

	std::vector<Statement> resultVector;

	while(statements != nullptr)
	{
		auto* statement = statements->statement();
		if(statement == nullptr)
		{
			break;
		}

		//clear info
		kind = "";
		ident = nullptr;
		expr = nullptr;
		condition = nullptr;
		MicroCParser::CallsContext* call = nullptr;
		body.clear();
		elseBody.clear();
		
		auto* base = statement->base_stmt();

		if(base == nullptr)
		{
			MicroCParser::CondContext* antlrCondition = nullptr;
			condition = new ConditionNode;

			//first check if it is while or if conditional / loop
			if(statement->if_stmt() != nullptr)
			{
				antlrCondition = statement->if_stmt()->cond();
				kind = "if";
				body = bodyVector(statement->if_stmt()->statements(0));
				
				//check if it has other body
				if(statement->if_stmt()->statements().size() > 1)
				{
					elseBody = bodyVector(statement->if_stmt()->statements(1));
				}
			}
			else if(statement->while_stmt() != nullptr)
			{
				antlrCondition = statement->while_stmt()->cond();
				kind = "while";
				body = bodyVector(statement->while_stmt()->statements());
			}

			condition->leftExpression = antlrCondition->expr(0);
			condition->comparisonOp = antlrCondition->cmpop()->getText();
			condition->rightExpression = antlrCondition->expr(1);
		}
		//now go through other types of statements
		else if(base->assign_stmt() != nullptr)
		{
			kind = "assignment";
			ident = base->assign_stmt()->ident();
			expr = base->assign_stmt()->expr();
		}
		//read
		else if(base->read_stmt() != nullptr)
		{
			kind = "read";
			ident = base->read_stmt()->ident();
			expr = NULL;
		}
		//print
		else if(base->print_stmt() != nullptr)
		{
			kind = "print";
			ident = NULL;
			expr = base->print_stmt()->expr();
		}
		//return
		else if(base->return_stmt() != nullptr)
		{
			kind = "return";
			ident = NULL;
			expr = base->return_stmt()->expr();
		}
		//check if function call
		else if(base->calls() != nullptr)
		{
			kind = "call";
			call = base->calls();
		}
	
		resultVector.push_back({kind, ident, expr, builtExpression, condition, body, elseBody, call});
		//move loop forward
		statements = statements->statements();
	}

	return(resultVector);
}

//new func to check params, loc vars, and global vars
void checkAssignmentStuff(IRInstr& newIR)
{
	bool matched = 0;
	//check local vars
	for(int j=0; j < FUNCTIONSLIST[FUNCTIONI].localVs.size(); j++)
	{
		if(FUNCTIONSLIST[FUNCTIONI].localVs[j].name == newIR.destination)
		{
			newIR.type = FUNCTIONSLIST[FUNCTIONI].localVs[j].type;
			matched = 1;
			break;
		}
	}
	//check params
	if(matched == 0)
	{
		for(int j = 0; j < FUNCTIONSLIST[FUNCTIONI].parameters.size(); j++)
		{
			if(FUNCTIONSLIST[FUNCTIONI].parameters[j].name == newIR.destination)
			{
				newIR.type = FUNCTIONSLIST[FUNCTIONI].parameters[j].type;
				matched = 1;
				break;
			}
		}
	}
	//check global
	if(matched == 0)
	{
		for(int j = 0; j < SYMBOLTABLE.size(); j++)
		{
			if(SYMBOLTABLE[j].name == newIR.destination)
			{
				newIR.type = SYMBOLTABLE[j].type;
				matched = 1;
				break;
			}
		}
	}
}

void buildIR(std::vector<Statement> &statements, int &t, int &counter)
{
	for(int i=0; i < statements.size(); i++)
	{
		IRInstr newIR;
		std::string operand;
		
		if(statements[i].kind == "read")
		{
			newIR.destination = statements[i].ident->getText();
			newIR.operation = "read";

			//vars, global, params
			checkAssignmentStuff(newIR);

			IR.push_back({newIR.operation, newIR.type, newIR.destination, newIR.operand1, newIR.operand2, ""});
		}
		//go through expression
		else if((statements[i].builtExpression != nullptr))
		{
			operand = examineExpression(statements[i].builtExpression, t);
			//check for call
			if(statements[i].kind == "call")
			{
				//skip 
				continue;
			}
			if(statements[i].kind == "assignment")
			{
				newIR.operation = "copy";
				newIR.destination = statements[i].ident->getText();
				newIR.operand1 = operand;
				
				//vars, params, global
				checkAssignmentStuff(newIR);
			}

			else if(statements[i].kind == "print")
			{
				newIR.operation = "print";
				newIR.operand1 = operand;
				newIR.type = statements[i].builtExpression->type;
	
			}
			else if(statements[i].kind == "return")
			{
				newIR.operation = "return";
				newIR.operand1 = operand;
				newIR.type = statements[i].builtExpression->type;
			}
			IR.push_back({newIR.operation, newIR.type, newIR.destination, newIR.operand1, newIR.operand2, ""});
		}
		else if(statements[i].kind == "if" || statements[i].kind == "while")
		{
				//create labels
				std::string elseL = "else_" + std::to_string(counter++);
				std::string endL = "end_" + std::to_string(counter++);

				if(statements[i].kind == "if")
				{
					newIR.operand1 = examineExpression(statements[i].condition->builtLeftExpression, t);
					newIR.operand2 = examineExpression(statements[i].condition->builtRightExpression, t);
					newIR.type = statements[i].condition->builtLeftExpression->type;
					
					//FALSE branch to else/end
					newIR.operation = "false";

					//check if there is an else
					if(statements[i].elseBody.empty() == false)
					{
						newIR.destination = elseL;
					}
					else
					{
						newIR.destination = endL;
					}
					newIR.comparison = statements[i].condition->comparisonOp;

					//push in else or end
					IR.push_back(newIR);
					
					//call for body
					buildIR(statements[i].body, t, counter);

					if(statements[i].elseBody.empty() == false)
					{
						//jump instruction
						newIR.operation = "jump";
						newIR.destination = endL;
						IR.push_back(newIR);

						//else
						newIR.operation = "else";
						newIR.destination = elseL;
						IR.push_back(newIR);

						//check else body, will return immediately if empty
						buildIR(statements[i].elseBody, t, counter);
					}
					//end
					newIR.operation = "end";
					newIR.destination = endL;
					IR.push_back(newIR);

				}
				else if(statements[i].kind == "while")
				{
					//start
					std::string startL = "loop_" + std::to_string(counter++);
					newIR.operation = "start";
					newIR.destination = startL;
					IR.push_back(newIR);

					//condition calculations
					newIR.operand1 = examineExpression(statements[i].condition->builtLeftExpression, t);
					newIR.operand2 = examineExpression(statements[i].condition->builtRightExpression, t);
					newIR.type = statements[i].condition->builtLeftExpression->type;

					//false branch to end 
					newIR.operation = "false";
					newIR.destination = endL;
					newIR.comparison = statements[i].condition->comparisonOp;
					IR.push_back(newIR);

					buildIR(statements[i].body, t, counter);

					//jump instruction
					newIR.operation = "jump";
					newIR.destination = startL;
					IR.push_back(newIR);

					//end
					newIR.operation = "end";
					newIR.destination = endL;
					IR.push_back(newIR);
				}
		}
	}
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
			if(declarations->proto() != nullptr)
			{
				//skip proto
				declarations = declarations->decls();
				varDeclaration = declarations->var_decl();
				strDeclaration = declarations->str_decl();
				continue;
			}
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

		//function information start
		auto* functions = tree->functions();
		//initialize global function i to 0
		FUNCTIONI = 0;

		while(functions != nullptr) //while collecting functions still exist
		{
			//reinitialize everything every loop
			std::string name = "";
			std::string returnT = "";
			std::vector<Statement> stmts;
			std::vector<Symbol> localVs;
			std::vector<Symbol> parameters;

			auto* function = functions->function();
			name = function->ident()->getText();
			returnT = function->base_type()->getText();

			stmts = bodyVector(function->statements());

			auto* variable = function->var_decls();

			signed int offset = -4; //reset the offset for each function
			while(variable != nullptr)
			{
				auto* declaration = variable->var_decl();

				if(declaration == nullptr)
				{
					break;
				}
				localVs.push_back({declaration->ident()->getText(), declaration->base_type()->getText(), 0, "", 1, offset});
				offset -= 4;
				variable = variable->var_decls();
			}
			
			auto* parameter = function ->param();
			offset = 12;

			if(parameter->ident() != nullptr)
			{
				parameters.push_back({parameter->ident()->getText(), parameter->base_type()->getText(), 0, "", 1, offset});
				offset += 4;
			}

			auto* nextParameter = parameter->param2();
			//while loop for next param because that is the part that is recursive in my microc
			while(nextParameter != nullptr)
			{
				parameters.push_back({nextParameter->ident()->getText(), nextParameter->base_type()->getText(), 0, "", 1, offset});
				offset += 4;
				nextParameter = nextParameter->param2();
			}

			FUNCTIONSLIST.push_back({name, returnT, stmts, localVs, parameters}); //add function

			//move to next function
			functions = functions->functions();
		}
		//function information end
		
		//BEGIN AST

		//after collecting info, build AST, milestone 4 added loop for all functions
		for(int i = 0; i < FUNCTIONSLIST.size(); i++)
		{
			FUNCTIONI = i;
			buildAST(FUNCTIONSLIST[i].stmts);
		}
		//END AST

		//BEGIN IR
		int t = 0; //temporary counter
		//actual registers
		treg = 0;
		freg = 0;
		int counter = 0;
		std::string riscVdest;

		//move IR into function call so that it can be recursive
		//iterate through functions
		for(int i = 0; i < FUNCTIONSLIST.size(); i++)
		{
			FUNCTIONI = i;

			//get start
			IRInstr start, end; //I lowkey didn't know if this format was valid in C++ and tried it and it worked so nice
			start.operation = "function_start";
			start.destination = FUNCTIONSLIST[i].name;
			IR.push_back(start);

			//get the IR for inside the function
			buildIR(FUNCTIONSLIST[i].stmts, t, counter);

			//get end
			end.operation = "function_end";
			end.destination = FUNCTIONSLIST[i].name;
			IR.push_back(end);
		}
		//END IR

		//BEGIN RISC-V
		FILE* outputFile = fopen(argv[2], "w");

		if(outputFile == nullptr)
		{
			return(1);
		}
		//.text

		//updated from readme
		fprintf(outputFile, ".section .text\nMV fp, sp\nJR main\nHALT\n\n");

		FILE* finalOutput = outputFile;
		FILE* functionBody = nullptr;

		for(int i=0; i < IR.size(); i++)
		{
			std::string sourceReg = "";
			std::string sourceText = "";
            std::string instruction = "";

			//CHECK RETURN FIRST
			if(IR[i].operation == "return")
			{
				if(IR[i].type == "float")
				{
					sourceReg = "f" + std::to_string(freg++);
					instruction = "FSW";
				}
				else
				{
					sourceReg = "t" + std::to_string(treg++);
					instruction = "SW";
				}

				//load return
				sourceText = storeType(IR[i].operand1, IR[i].type, sourceReg);
				fprintf(outputFile, "%s", sourceText.c_str());
				//store return
				fprintf(outputFile, "%s %s, 8(fp)\n", instruction.c_str(), sourceReg.c_str());
				//jump
				fprintf(outputFile, "J return_%s\n", FUNCTIONSLIST[FUNCTIONI].name.c_str());

				continue;
			}
			//check if function start flag to label a new function block
			if(IR[i].operation == "function_start")
			{
				for(int j = 0; j < FUNCTIONSLIST.size(); j++)
				{
					if(FUNCTIONSLIST[j].name == IR[i].destination)
					{
						FUNCTIONI = j;
						break;
					}
				}

				//reset for a new function block
				treg = 0;
				freg = 0;
				MAPPING.clear();

				fprintf(outputFile, "%s:\n", IR[i].destination.c_str());

				//old frame ptr
				fprintf(outputFile, "SW fp, 0(sp)\n");
				//func frame ptr
				fprintf(outputFile, "MV fp, sp\n");
				//make room for frame
				fprintf(outputFile, "ADDI sp, sp, -4\n");
				//print space necessary for local variables
				if((FUNCTIONSLIST[FUNCTIONI].localVs.size() * 4) > 0)
				{
					fprintf(outputFile, "ADDI sp, sp, -%d\n", (int)(FUNCTIONSLIST[FUNCTIONI].localVs.size() * 4));
				}

				functionBody = tmpfile();
				if(functionBody == nullptr)
				{
					fclose(finalOutput);
					return(1);
				}
				outputFile = functionBody;

				continue;
			}
			if(IR[i].operation == "function_end")
			{
				outputFile = finalOutput;
				int chr;

				//int reg / float reg
				for(int j = 0; (j < treg) || (j < freg); j++)
				{
					if(j < treg)
					{
						fprintf(outputFile, "SW t%d, 0(sp)\n", j);
						fprintf(outputFile, "ADDI sp, sp, -4\n");
					}
					if(j < freg)
					{
						fprintf(outputFile, "FSW f%d, 0(sp)\n", j);
						fprintf(outputFile, "ADDI sp, sp, -4\n");
					}
				}
				//move to beginning
				fseek(functionBody, 0, SEEK_SET);
				chr = fgetc(functionBody);

				//go char by char writing output
				while(chr >- 0)
				{
					fputc(chr, outputFile);
					chr = fgetc(functionBody);
				}
				fclose(functionBody);
				functionBody = nullptr;

				fprintf(outputFile, "return_%s:\n", IR[i].destination.c_str());

				int regcount = treg;
					
				if(freg > regcount)
				{
					regcount = freg;
				}

				for(int j = regcount; (j > 0);)
				{
					j--;

					if(j < freg)
					{
						fprintf(outputFile, "ADDI sp, sp, 4\n");
						fprintf(outputFile, "FLW f%d, 0(sp)\n", j);
					}

					if(j < treg)
					{
						fprintf(outputFile, "ADDI sp, sp, 4\n");
						fprintf(outputFile, "LW t%d, 0(sp)\n", j);
					}
				}
					
				fprintf(outputFile, "MV sp, fp\n");
				fprintf(outputFile, "LW fp, 0(sp)\n");
				fprintf(outputFile, "RET\n");

				continue;
			}
			//check if function call
			if(IR[i].operation == "call")
			{
				int functionCalled = -1;

				//find the function that was called
				for(int j = 0; j < FUNCTIONSLIST.size(); j++)
				{
					if(FUNCTIONSLIST[j].name == IR[i].operand1)
					{
						functionCalled = j;
						break;
					}
				}

				//push
				for(int j = IR[i].arguments.size(); j > 0;)
				{
					j--;

					std::string argType = FUNCTIONSLIST[functionCalled].parameters[j].type;

					if(argType == "float")
					{
						sourceReg = "f" + std::to_string(freg++);
						instruction = "FSW";
					}
					else
					{
						sourceReg = "t" + std::to_string(treg++);
						instruction = "SW";
					}

					sourceText = storeType(IR[i].arguments[j], argType, sourceReg);
					fprintf(outputFile, "%s", sourceText.c_str());
					fprintf(outputFile, "%s %s, 0(sp)\n", instruction.c_str(), sourceReg.c_str());
					fprintf(outputFile, "ADDI sp, sp, -4\n");
				}

				//write assembly for slots
				fprintf(outputFile, "ADDI sp, sp, -4\n");
				fprintf(outputFile, "SW ra, 0(sp)\n");
				fprintf(outputFile, "ADDI sp, sp, -4\n");
				fprintf(outputFile, "JR %s\n", IR[i].operand1.c_str());

				fprintf(outputFile, "ADDI sp, sp, 4\n");
				fprintf(outputFile, "LW ra, 0(sp)\n");
				fprintf(outputFile, "ADDI sp, sp, 4\n");

				if(IR[i].type == "float")
				{
					sourceReg = "f" + std::to_string(freg++);
					instruction = "FLW";
				}
				else
				{
					sourceReg = "t" + std::to_string(treg++);
					instruction = "LW";
				}

				fprintf(outputFile, "%s %s, 0(sp)\n", instruction.c_str(), sourceReg.c_str());
				MAPPING.push_back({IR[i].destination, sourceReg});

				if((IR[i].arguments.size() * 4) > 0)
				{
					fprintf(outputFile, "ADDI sp, sp, %d\n", (int)(IR[i].arguments.size() * 4));
				}

				continue;
			}

			//milestone 3 additions

			//check start, else, end
			else if(IR[i].operation == "start" || IR[i].operation == "else" || IR[i].operation == "end")
			{
				fprintf(outputFile, "%s:\n", IR[i].destination.c_str());
			}
			//check jump
			else if(IR[i].operation == "jump")
			{
				fprintf(outputFile, "J %s\n", IR[i].destination.c_str());
			}
			//check false
			else if(IR[i].operation == "false")
			{
				std::string printOp = ""; //int instr

				std::string fprintOp = ""; //float instr
				std::string bf = ""; //branch when false
				std::string third = ""; //third thing printed in float
				std::string fourth = ""; //fourth thing printed in float

				std::string reg2;
				std::string sourceText2;

				if(IR[i].type == "int")
				{
					sourceReg = "t" + std::to_string(treg++);
					reg2 = "t" + std::to_string(treg++);
				}
				else
				{
					sourceReg = "f" + std::to_string(freg++);
					reg2 = "f" + std::to_string(freg++);
				}

				sourceText = storeType(IR[i].operand1, IR[i].type, sourceReg);
				sourceText2 = storeType(IR[i].operand2, IR[i].type, reg2);

				//get comparisons
				if(IR[i].comparison == "<")
				{
					printOp = "BGE";

					fprintOp = "FLT.S";
					bf = "BEQ";
					third = sourceReg;
					fourth = reg2;
				}
				if(IR[i].comparison == "<=")
				{
					printOp = "BGT";

					fprintOp = "FLE.S";
					bf = "BEQ";
					third = sourceReg;
					fourth = reg2;
				}
				if(IR[i].comparison == ">")
				{
					printOp = "BLE";

					fprintOp = "FLT.S";
					bf = "BEQ";
					third = reg2;
					fourth = sourceReg;
				}
				if(IR[i].comparison == ">=")
				{
					printOp = "BLT";

					fprintOp = "FLE.S";
					bf = "BEQ";
					third = reg2;
					fourth = sourceReg;
				}
				if(IR[i].comparison == "==")
				{
					printOp = "BNE";

					fprintOp = "FEQ.S";
					bf = "BEQ";
					third = sourceReg;
					fourth = reg2;
				}
				if(IR[i].comparison == "!=")
				{
					printOp = "BEQ";

					fprintOp = "FEQ.S";
					bf = "BNE";
					third = sourceReg;
					fourth = reg2;
				}
				
				//printing
				std::string resultReg = "t" + std::to_string(treg++);
				
				fprintf(outputFile, "%s", sourceText.c_str());
				fprintf(outputFile, "%s", sourceText2.c_str());

				if(IR[i].type == "int")
				{
					fprintf(outputFile, "%s %s, %s, %s\n", printOp.c_str(), sourceReg.c_str(), reg2.c_str(), IR[i].destination.c_str());
				}
				else
				{
					fprintf(outputFile, "%s %s, %s, %s\n", fprintOp.c_str(), resultReg.c_str(), third.c_str(), fourth.c_str());
					fprintf(outputFile, "%s %s, x0, %s\n", bf.c_str(), resultReg.c_str(), IR[i].destination.c_str());
				}
			}

			//get operation

			//NUMERICAL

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
                            if(IR[i].type == "float")
							{
								instruction = "GETF";
							}
							else
							{
								instruction = "GETI";
							}
							
                            fprintf(outputFile, "%s %s\n", instruction.c_str(), sourceReg.c_str());
                        }

						bool matched = 0;
						for(int k = 0; k < FUNCTIONSLIST[FUNCTIONI].localVs.size();k++)
						{
							if(FUNCTIONSLIST[FUNCTIONI].localVs[k].name == IR[i].destination)
							{
								if(IR[i].type == "float")
								{
									instruction = "FSW";
								}
								else
								{
									instruction = "SW";
								}

								fprintf(outputFile, "%s %s, %d(fp)\n", instruction.c_str(), sourceReg.c_str(), FUNCTIONSLIST[FUNCTIONI].localVs[k].stackOffset);
								matched = 1;
								break;
							}
						}
						//param
						if(matched == 0)
						{
							for(int k = 0; k < FUNCTIONSLIST[FUNCTIONI].parameters.size(); k++)
							{
								if(FUNCTIONSLIST[FUNCTIONI].parameters[k].name == IR[i].destination)
								{
									if(IR[i].type == "float")
									{
										instruction = "FSW";
									}
									else
									{
										instruction = "SW";
									}

									fprintf(outputFile, "%s %s, %d(fp)\n", instruction.c_str(), sourceReg.c_str(), FUNCTIONSLIST[FUNCTIONI].parameters[k].stackOffset);
									matched = 1;
									break;
								}
							}
						}
						//global
						if(matched == 0)
						{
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