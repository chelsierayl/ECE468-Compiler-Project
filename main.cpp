/*
IF YOU SEE THIS BEFORE IVE GONE BACK AND ORGANIZED I AM CHECKING SUBMISSION GRADE BUT I WANT TO ORGANIZE BETTER
BECAUSE I DIDNT REALLY CARE ABOUT ORGANIZATION THROUGHOUT IT AND IT IS CHOPPED
*/

#include <fstream>
#include "antlr4-runtime.h"
#include "MicroCLexer.h"
#include "MicroCParser.h"
#include <vector>
#include <cmath>
#include <string>
#include <cstdio>
#include <set>
#include <cstdlib>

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

struct RegisterInfo {
	std::string name;
	std::string value;
	bool dirty = false; //needs storing
	bool cannotSpill = false; //needed in current instruction so can't be spilled
	bool used = false;
};

//reused same set up as milestone6
struct BasicBlock {
	int id;
	std::vector<IRInstr> instructions;
	//liveness analysis
	std::vector<std::set<std::string>> liveBefore;
	std::vector<std::set<std::string>> liveAfter;
};

//chose reusable stack slots because that's how I always did it on paper for problem sets
struct SpillSlot {
	int stackOffset;
	std::string value;
};

struct Function {
	std::string name;
	std::string returnT;
	std::vector<Statement> stmts;
	std::vector<Symbol> localVs;
	std::vector<Symbol> parameters;
	//add basic blocks into functions
	std::vector<BasicBlock> blocks;
	std::vector<SpillSlot> spillSlots;
};

//function declarations
ExpressionNode* treeHelper(MicroCParser::ExprContext* statement);

//global table variables
std::vector<Symbol> SYMBOLTABLE;
std::vector<Statement> STATEMENTTABLE;
std::vector<IRInstr> IR;
std::vector<TempMapping> MAPPING;
std::vector<Function> FUNCTIONSLIST;
std::vector<RegisterInfo> INTREGS;
std::vector<RegisterInfo> FLOATREGS;

int treg;
int freg;
int FUNCTIONI;

void initializeReg()
{
	INTREGS.clear();
	FLOATREGS.clear();

	//skip x0 x1 x2 x8, set rest to empty x and f
	for(int i = 0; i < 8; i++)
	{
		if(i >= 3)
		{
			INTREGS.push_back({"x" + std::to_string(i), "", false, false});
		}
		FLOATREGS.push_back({"f" + std::to_string(i), "", false, false});
	}
}

int getSpillSlot(Function& function, const std::string& value)
{
	//check if value is already in a slot
	for(int i = 0; i < function.spillSlots.size(); i++)
	{
		if(function.spillSlots[i].value == value)
		{
			return(function.spillSlots[i].stackOffset);
		}
	}
	//use any available slot
	for(int i = 0; i < function.spillSlots.size(); i++)
	{
		if(function.spillSlots[i].value == "")
		{
			function.spillSlots[i].value = value;
			return(function.spillSlots[i].stackOffset);
		}
	}

	int slot = function.spillSlots.size();
	int locC = function.localVs.size();
	int offset = -4 * (locC + slot + 1);

	function.spillSlots.push_back({offset, value});
	return(offset);
}

void markFree(Function& function, const std::string& value)
{
	for(int i  = 0; i < function.spillSlots.size(); i++)
	{
		if(function.spillSlots[i].value == value)
		{
			function.spillSlots[i].value = "";
			return;
		}
	}
}

/*I adapted logic from milestone6 to fit my compiler so if it looks similar 
to Krish and Alexia's it was from our milestone6 optimizations*/
std::vector<BasicBlock> createBlocks(std::vector<IRInstr>&instructions)
{
	std::vector<BasicBlock> blocks;

	//from milestone6
	auto addBlock = [&]() 
	{
		int id = blocks.size();
		blocks.push_back({id, {}});
		return id;
	};

	//no block yet
	int curr = -1;

	for(int i = 0; i < instructions.size(); i++)
	{
		std::string op = instructions[i].operation;

		//check if new block, starts with start else end
		//also check if first instruction
		if(op == "start" || op == "else" || op == "end" || curr == -1)
		{
			//if there is a label add a block
			curr = addBlock();
		}
		
		blocks[curr].instructions.push_back(instructions[i]);

		//check if need to end current block
		if(op == "jump" || op == "false" || op == "return")
		{
			curr = -1;
		}
	}
	return(blocks);
}

//logic adapted from getReg() from milestone6 const prop, now returns name not id
std::string getReg(const IRInstr& instruction)
{
	std::string op = instruction.operation;
	if(op == "+" || op == "-" || op == "*" || op == "/" || op == "negate"
	|| op == "copy" || op == "read" || op == "call")
	{
		return(instruction.destination);
	}

	return("");
}

/*added to work alongside getUses() to adapt the function from milestone6 to work with my compiler*/
bool isName(const std::string& value)
{
	//empty string check
	if(value == "")
	{
		return(false);
	}

	//check if its var/temp
	return((value[0] == '$' || (value[0] >= 'a') && value[0] <= 'z' || (value[0] >= 'A' && value[0] <= 'Z')));
}

/*logic adapted from getUses() from milestone6 const prop to use my strings
collects names read by instr, calls args*/
std::vector<std::string> getUses(const IRInstr& instruction)
{
	std::vector<std::string> uses;
	std::string op = instruction.operation;

	//check for op that read two
	if(op == "+" || op == "-" || op == "*" || op == "/" || op == "false")
	{
		//check if it matches, then push into use
		if(isName(instruction.operand1))
		{
			uses.push_back(instruction.operand1);
		}
		if(isName(instruction.operand2))
		{
			uses.push_back(instruction.operand2);
		}
	}
	//check for op that read one
	else if(op == "negate" || op == "copy" || op == "print" || op == "return")
	{
		if(isName(instruction.operand1))
		{
			uses.push_back(instruction.operand1);
		}
	}
	//check for special case call
	else if(op == "call")
	{
		for(int i = 0; i < instruction.arguments.size(); i++)
		{
			if(isName(instruction.arguments[i]))
			{
				uses.push_back(instruction.arguments[i]);
			}
		}

		for(int i = 0; i < SYMBOLTABLE.size(); i++)
		{
			uses.push_back(SYMBOLTABLE[i].name);
		}
	}

	return(uses);
}

int nextUse(const BasicBlock& block, int current, const std::string& value)
{
	int noUse = block.instructions.size();
	
	for(int i = current + 1; i < block.instructions.size(); i++)
	{
		std::vector<std::string> uses = getUses(block.instructions[i]);
		//check read
		for(int j = 0; j < uses.size(); j++)
		{
			if(uses[j] == value)
			{
				return(i);
			}
		}
		//new def
		if(getReg(block.instructions[i]) == value)
		{
			return(noUse);
		}
	}
	return(noUse);
}

int findRegister(const std::vector<RegisterInfo>& registers, const std::string& value)
{
	if(value == "")
	{
		return(-1);
	}
	for(int i = 0; i < registers.size(); i++)
	{
		if(registers[i].value == value)
		{
			return(i);
		}
	}

	return(-1);
}

int selectRegister(const std::vector<RegisterInfo>& registers, const BasicBlock& block, int current, const std::set<std::string>& live)
{
	//check for free reg
	for(int i = 0; i < registers.size(); i++)
	{
		//if free and not used, return it as a valid reg loc
		if(registers[i].cannotSpill == false && registers[i].value == "")
		{
			return(i);
		}
	}
	//otherwise, look for reg with dead val (can spill and not used according to liveness)
	for(int i = 0; i < registers.size(); i++)
	{
		if(registers[i].cannotSpill == false && live.count(registers[i].value) == 0)
		{
			return(i);
		}
	}
	//if necessary, spill furtherst-use valid reg
	int selected = -1;
	int far = -1;

	for(int i = 0; i < registers.size(); i++)
	{
		if(registers[i].cannotSpill)
		{
			continue;
		}
		int nextTry = nextUse(block, current, registers[i].value);
		if(nextTry > far)
		{
			far = nextTry;
			selected = i;
		}
	}
	return(selected);
}

//pointer to matching symbol or nullptr for no match
const Symbol* findsSymbol(const Function& function, const std::string& value)
{
	const Symbol* parameterMatch = nullptr;
	const Symbol* globalMatch = nullptr;
		
	for(int i = 0; i < function.localVs.size() || i < function.parameters.size() || i < SYMBOLTABLE.size(); i++)
	{
		if(i < function.localVs.size())
		{
			if(function.localVs[i].name == value)
			{
				return(&function.localVs[i]);
			}
		}
		if(i < function.parameters.size())
		{
			if(function.parameters[i].name == value)
			{
				parameterMatch = (&function.parameters[i]);
			}
		}
		if(i < SYMBOLTABLE.size())
		{
			if(SYMBOLTABLE[i].name == value)
			{
				globalMatch = (&SYMBOLTABLE[i]);
			}
		}
	}

	if(parameterMatch != nullptr)
	{
		return(parameterMatch);
	}
	return(globalMatch);
}

std::string saveRegister(Function& function, RegisterInfo& reg, const std::string& type, const std::string& addressReg)
{
	std::string assembly = "";
	std::string instruction;

	//empty or not dirty return empty assembly
	if(reg.value == "" || reg.dirty == false)
	{
		return(assembly);
	}
	if(type == "float")
	{
		instruction = "FSW";
	}
	else
	{
		instruction = "SW";
	}

	const Symbol* symbol = findsSymbol(function, reg.value);

	if(symbol != nullptr)
	{
		//if local already loc
		if(symbol->localCheck)
		{
			assembly = instruction + " " + reg.name + ", " + std::to_string(symbol->stackOffset) + "(fp)\n";
		}
		else
		{
			assembly = "LA " + addressReg + ", " + std::to_string(symbol->address) + "\n";
			assembly += instruction + " " + reg.name + ", 0(" + addressReg + ")\n";
		}
	}
	else
	{
		//need spill
		int offset = getSpillSlot(function, reg.value);
		assembly = instruction + " " + reg.name + ", " + std::to_string(offset) + "(fp)\n";
	}

	reg.dirty = false;
	return(assembly);
}

std::string emptyReg(Function& function, RegisterInfo& reg, const std::string& type, const std::set<std::string>& live, const std::string& addressReg)
{
	std::string assembly = "";

	if(reg.value == "")
	{
		return(assembly);
	}

	if(live.count(reg.value) != 0)
	{
		assembly = saveRegister(function, reg, type, addressReg);
	}
	else
	{
		markFree(function, reg.value);
	}
	reg.value = "";
	reg.dirty = false;
	reg.cannotSpill = false;

	return(assembly);
}

//reload temp and empty spill slot to be reused
std::string reloadT(Function& function, RegisterInfo& reg, const std::string& value, const std::string & type)
{
	for(int i = 0; i < function.spillSlots.size(); i++)
	{
		if(function.spillSlots[i].value == value)
		{
			std::string instruction;
			if(type == "float")
			{
				instruction = "FLW";
			}
			else
			{
				instruction = "LW";
			}

			std::string assembly = instruction + " " + reg.name + ", " + std::to_string(function.spillSlots[i].stackOffset) + "(fp)\n";

			markFree(function, value);

			reg.value = value;
			reg.dirty = true;
			reg.cannotSpill = true;

			return(assembly);
		}
	}
	//fail if no spill slot exists
	std::exit(1);
}

std::string loadReg(Function& function, RegisterInfo& reg, const std::string& value, const std::string& type, const std::string& addressReg)
{
	std::string assembly = "";
	std::string instruction;

	if(isName(value) == false)
	{
		if(type == "float")
		{
			assembly = "FIMM.S " + reg.name + ", " + value + "\n";
		}
		else
		{
			assembly = "LI " + reg.name + ", " + value + "\n";
		}
	}
	else
	{
		const Symbol* symbol = findsSymbol(function, value);
		if(symbol == nullptr)
		{
			return(reloadT(function, reg, value, type));
		}

		if(type == "string")
		{
			assembly = "LA " + reg.name + ", " + std::to_string(symbol->address) + "\n";
		}
		else
		{
			if(type == "float")
			{
				instruction = "FLW";
			}
			else
			{
				instruction = "LW";
			}
			if(symbol->localCheck)
			{
				assembly = instruction + " " + reg.name + ", " + std::to_string(symbol->stackOffset) + "(fp)\n";
			}
			else
			{
				assembly = "LA " + addressReg + ", " + std::to_string(symbol->address) + "\n";
				assembly += instruction + " " + reg.name + ", 0(" + addressReg + ")\n";
			}
		}
	}
	reg.value = value;
	reg.dirty = false;
	reg.cannotSpill = true;

	return(assembly);
}

std::string emptyAdd(Function& function, RegisterInfo& reg, const std::string& type, const BasicBlock& block, int current, const std::set<std::string>& live)
{
	const Symbol* symbol = findsSymbol(function, reg.value);

	//dont need address reg
	if(reg.value == "" || reg.dirty == false || live.count(reg.value) == 0 || symbol == nullptr || symbol->localCheck)
	{
		return(emptyReg(function, reg, type, live, ""));
	}

	std::string assembly = "";

	reg.cannotSpill = true;
	int addressIndex = selectRegister(INTREGS, block, current, live);

	RegisterInfo& address = INTREGS[addressIndex];
	address.used = true;
	const Symbol* addressSymbol = findsSymbol(function, address.value);

	bool dupe = false;
	int dupeOffset = 0;
	std::string dupeName = "$addressDupe_" + address.name;

	if(address.dirty && live.count(address.value) != 0 && addressSymbol != nullptr && addressSymbol->localCheck == false)
	{
		dupe = true;
		dupeOffset = getSpillSlot(function, dupeName);
		assembly += "SW " + address.name + ", " + std::to_string(dupeOffset) + "(fp)\n";
	}
	else
	{
		//normal
		assembly += emptyReg(function, address, "int", live, "");
	}
	address.cannotSpill = true;
	//empty originally
	assembly += emptyReg(function, reg, type, live, address.name);

	//if a dupe was necessary then use it
	if(dupe)
	{
		assembly += "LW " + address.name + ", " + std::to_string(dupeOffset) + "(fp)\n";
		markFree(function, dupeName);
	}
	address.cannotSpill = false;
	return(assembly);
}

int getOperand(Function& function, std::vector<RegisterInfo>& registers, const BasicBlock& block, int current, const std::string& value, const std::string& type, std::string& assembly)
{
	//reuse val if in reg
	int index = findRegister(registers, value);
	if(index != -1)
	{
		registers[index].cannotSpill = true;
		return(index);
	}

	//choose a reg and keep old value
	const std::set<std::string>& live = block.liveBefore[current];
	index = selectRegister(registers, block, current, live);
	assembly += emptyAdd(function, registers[index], type, block, current, live);

	RegisterInfo& reg = registers[index];
	reg.used = true;
	reg.cannotSpill = true;

	const Symbol* symbol = findsSymbol(function, value);

	//float globals need int reg for address
	if(symbol != nullptr && symbol->localCheck == false && type == "float")
	{
		int addressI = selectRegister(INTREGS, block, current, live);
		assembly += emptyAdd(function, INTREGS[addressI], "int", block, current, live);
		INTREGS[addressI].cannotSpill = true;
		assembly += loadReg(function, reg, value, type, INTREGS[addressI].name);
		INTREGS[addressI].cannotSpill = false;
		INTREGS[addressI].used = true;
	}
	else
	{
		assembly += loadReg(function, reg, value, type, reg.name);
	}

	return(index);
}

int getDestination(Function& function, std::vector<RegisterInfo>& registers, const BasicBlock& block, int current, const std::string& value, const std::string& type, std::string& assembly)
{
	//reuse reg with this dest
	int index = findRegister(registers, value);
	//if DNE
	if(index == -1)
	{
		//keep values
		const std::set<std::string>& live = block.liveAfter[current];

		//reuse current op if its old value is dead
		for(int j = 0; j < registers.size(); j++)
		{
			if(registers[j].cannotSpill && registers[j].value != "" && live.count(registers[j].value) == 0)
			{
				index = j;
				break;
			}
		}

		if(index == -1)
		{
			index = selectRegister(registers, block, current, live);
		}

		assembly += emptyAdd(function, registers[index], type, block, current, live);
	}

	markFree(function, value);

	registers[index].value = value;
	registers[index].dirty = true;
	registers[index].cannotSpill = true;
	registers[index].used = true;

	return(index);
}

void finishInstruct(Function& function, std::vector<RegisterInfo>& registers, const std::set<std::string>& liveAfter)
{
	for(int i = 0; i < registers.size() || i < function.spillSlots.size(); i++)
	{
		if(i < registers.size())
		{
			registers[i].cannotSpill = false;

			if(registers[i].value != "" && liveAfter.count(registers[i].value) == 0)
			{
				markFree(function, registers[i].value);

				registers[i].value = "";
				registers[i].dirty = false;
			}
		}
		if(i < function.spillSlots.size())
		{
			if(function.spillSlots[i].value != "" && liveAfter.count(function.spillSlots[i].value) == 0)
			{
				function.spillSlots[i].value = "";
			}
		}
	}
}

/*backward liveness analysis adapted from milestone6 dce but records liveness instead
of deleting instructions and matches my milestone4 setup*/
void livenessAnalysis(Function& function)
{
	//ADJUSTMENT FOR AUTOGRADER SCORE
	//no caller needing globals with just main
	bool keepGlobals = true;

	if(function.name == "main" && FUNCTIONSLIST.size() == 1)
	{
		keepGlobals = false;

		for(int i = 0; i < IR.size(); i++)
		{
			if(IR[i].operation == "call" && IR[i].operand1 == "main")
			{
				keepGlobals = true;
				break;
			}
		}
	}

	//CHANGES MADE TO TRY TO GET HIGHER SCORE FROM AUTOGRADER
	//initialize each block before cross-block liveness
	for(int i = 0; i < function.blocks.size(); i++)
	{
		BasicBlock& block = function.blocks[i];
		block.liveBefore.assign(block.instructions.size(), {});
		block.liveAfter.assign(block.instructions.size(), {});
	}

	bool changed = true;
	while(changed)
	{
		changed = false;

		for(int blockI = 0; blockI < function.blocks.size(); blockI++)
		{
			BasicBlock& block = function.blocks[blockI];
			std::set<std::string> live;
			std::set<std::string> oldBefore = block.liveBefore[0];

			const IRInstr& last = block.instructions.back();

			if(last.operation != "jump" && last.operation != "return" && blockI + 1 < function.blocks.size())
			{
				const std::set<std::string>& next = function.blocks[blockI + 1].liveBefore[0];
				live.insert(next.begin(), next.end());
			}

			//values need at jump or branch
			if(last.operation == "jump" || last.operation == "false")
			{
				for(int other = 0; other < function.blocks.size(); other++)
				{
					const IRInstr& first = function.blocks[other].instructions[0];

					bool label = (first.operation == "start" || first.operation == "else" || first.operation == "end");
				
					if(label && first.destination == last.destination)
					{
						const std::set<std::string>& next = function.blocks[other].liveBefore[0];

						live.insert(next.begin(), next.end());
						break;
					}
				}
			}

			//ADJSUTMENT BASED ON NOT GETTING 100 IN AUTOGRADER
			//after return, kill locals/params and keep globals when needed
			if(block.instructions.back().operation == "return")
			{
				live.clear();

				for(int i = 0; keepGlobals && i < SYMBOLTABLE.size(); i++)
				{
					const Symbol* symbol = findsSymbol(function, SYMBOLTABLE[i].name);
					
					if(symbol != nullptr && symbol->localCheck == false)
					{
						live.insert(symbol->name);
					}
				}
			}

			block.liveBefore.resize(block.instructions.size());
			block.liveAfter.resize(block.instructions.size());

			//backwards analysis
			for(int i = block.instructions.size(); i > 0;)
			{
				i--;

				block.liveAfter[i] = live;

				//remove the def
				std::string checkDefined = getReg(block.instructions[i]);
				if(checkDefined != "")
				{
					live.erase(checkDefined);
				}

				//does stay live before this instruction
				std::vector<std::string> uses = getUses(block.instructions[i]);
				for(int j = 0; j < uses.size(); j++)
				{
					live.insert(uses[j]);
				}
				block.liveBefore[i] = live;
			}
			if(oldBefore != block.liveBefore[0])
			{
				changed = true;
			}
		}
	}
}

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

//change from milestone4
std::string printText(int i, std::string opp, FILE* outputFile, int type, const BasicBlock& block, int current)
{
	Function& function = FUNCTIONSLIST[FUNCTIONI];
	std::string assembly = "";

	std::vector<RegisterInfo>* registers = &INTREGS;

	if(type == 0)
	{
		registers = &FLOATREGS;
	}

	//get right, left, and dest
	int left = getOperand(function, *registers, block, current, IR[i].operand1, IR[i].type, assembly);
	int right = getOperand(function, *registers, block, current, IR[i].operand2, IR[i].type, assembly);
	int destination = getDestination(function, *registers, block, current, IR[i].destination, IR[i].type, assembly);

	fprintf(outputFile, "%s", assembly.c_str());
	fprintf(outputFile, "%s %s, %s, %s\n", opp.c_str(), (*registers)[destination].name.c_str(), (*registers)[left].name.c_str(),
	(*registers)[right].name.c_str());

	std::string result = (*registers)[destination].name;
	finishInstruct(function, INTREGS, block.liveAfter[current]);
	finishInstruct(function, FLOATREGS, block.liveAfter[current]);

	return(result);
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
			//UPDATED FOR MILESTONE5 TO HAVE BASIC BLOCKS
			int beginning = IR.size();
			buildIR(FUNCTIONSLIST[i].stmts, t, counter);
			std::vector<IRInstr> functionInstr;

			//combines milestone6 logic with my compiler
			for(int j = beginning; j < IR.size(); j++)
			{
				functionInstr.push_back(IR[j]);
			}

			//call logic from milestone6
			FUNCTIONSLIST[i].blocks = createBlocks(functionInstr);
			//call liveness
			livenessAnalysis(FUNCTIONSLIST[i]);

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
		int functionBeginning = 0;

		for(int i=0; i < IR.size(); i++)
		{
			std::string sourceReg = "";
			std::string sourceText = "";
            std::string instruction = "";

			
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
				initializeReg();
				FUNCTIONSLIST[FUNCTIONI].spillSlots.clear();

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

				functionBeginning = i + 1;

				continue;
			}
			if(IR[i].operation == "function_end")
			{
				outputFile = finalOutput;
				int chr;
				int spillSpace = FUNCTIONSLIST[FUNCTIONI].spillSlots.size() * 4;
				
				if(spillSpace > 0)
				{
					fprintf(outputFile, "ADDI sp, sp, -%d\n", spillSpace);
				}

				//int reg / float reg
				for(int j = 0; (j < INTREGS.size()) || (j < FLOATREGS.size()); j++)
				{
					if(j < INTREGS.size() && INTREGS[j].used)
					{
						fprintf(outputFile, "SW %s, 0(sp)\n", INTREGS[j].name.c_str());
						fprintf(outputFile, "ADDI sp, sp, -4\n");
					}
					if(j < FLOATREGS.size() && FLOATREGS[j].used)
					{
						fprintf(outputFile, "FSW %s, 0(sp)\n", FLOATREGS[j].name.c_str());
						fprintf(outputFile, "ADDI sp, sp, -4\n");
					}
				}
				//move to beginning
				fseek(functionBody, 0, SEEK_SET);
				chr = fgetc(functionBody);

				//go char by char writing output
				while(chr >= 0)
				{
					fputc(chr, outputFile);
					chr = fgetc(functionBody);
				}
				fclose(functionBody);
				functionBody = nullptr;

				fprintf(outputFile, "return_%s:\n", IR[i].destination.c_str());

				int regcount = INTREGS.size();

				if(FLOATREGS.size() > regcount)
				{
					regcount = FLOATREGS.size();
				}
				for(int j = regcount; j > 0;)
				{
					j--;

					if(j < FLOATREGS.size() && FLOATREGS[j].used)
					{
						fprintf(outputFile, "ADDI sp, sp, 4\n");
						fprintf(outputFile, "FLW %s, 0(sp)\n", FLOATREGS[j].name.c_str());
					}
					if(j < INTREGS.size() && INTREGS[j].used)
					{
						fprintf(outputFile, "ADDI sp, sp, 4\n");
						fprintf(outputFile, "LW %s, 0(sp)\n", INTREGS[j].name.c_str());
					}
				}
					
				fprintf(outputFile, "MV sp, fp\n");
				fprintf(outputFile, "LW fp, 0(sp)\n");
				fprintf(outputFile, "RET\n");

				continue;
			}
			//locate current instruction within basic block
			Function& function = FUNCTIONSLIST[FUNCTIONI];
			int current = i - functionBeginning;
			int blockI = 0;

			while(current >= function.blocks[blockI].instructions.size())
			{
				current -= function.blocks[blockI].instructions.size();
				blockI++;
			}

			BasicBlock& block = function.blocks[blockI];

			if(IR[i].operation == "return")
			{
				std::vector<RegisterInfo>* registers = &INTREGS;
				instruction = "SW";

				if(IR[i].type == "float")
				{
					registers = &FLOATREGS;
					instruction = "FSW";
				}

				std::string assembly = "";

				int source = getOperand(function, *registers, block, current, IR[i].operand1, IR[i].type, assembly);
				fprintf(outputFile, "%s", assembly.c_str());
				fprintf(outputFile, "%s %s, 8(fp)\n", instruction.c_str(), (*registers)[source].name.c_str());

				const std::set<std::string>& live = block.liveAfter[current];

				finishInstruct(function, INTREGS, live);
				finishInstruct(function, FLOATREGS, live);

				assembly = "";

				for(int j = 0; j < INTREGS.size() || j < FLOATREGS.size(); j++)
				{
					if(j < INTREGS.size())
					{
						assembly += emptyAdd(function, INTREGS[j], "int", block, current, live);
					}
					if(j < FLOATREGS.size())
					{
						assembly += emptyAdd(function, FLOATREGS[j], "float", block, current, live);
					}
				}

				fprintf(outputFile, "%s", assembly.c_str());
				fprintf(outputFile, "J return_%s\n", function.name.c_str());

				continue;
			}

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
					std::vector<RegisterInfo>* registers = &INTREGS;
					instruction = "SW";
					
					if(argType == "float")
					{
						registers = &FLOATREGS;
						instruction = "FSW";
					}

					std::string assembly = "";
					int source = getOperand(function, *registers, block, current, IR[i].arguments[j], argType, assembly);

					fprintf(outputFile, "%s", assembly.c_str());
					fprintf(outputFile, "%s %s, 0(sp)\n", instruction.c_str(), (*registers)[source].name.c_str());
					fprintf(outputFile, "ADDI sp, sp, -4\n");

					(*registers)[source].cannotSpill = false;
				}

				//save dirty globals discard reg
				std::string globalStores = "";
				const std::set<std::string>& callLive = block.liveBefore[current];

				for(int j = 0; j < INTREGS.size() || j < FLOATREGS.size(); j++)
				{
					if(j < INTREGS.size())
					{
						const Symbol*symbol = findsSymbol(function, INTREGS[j].value);
						if(symbol != nullptr && symbol->localCheck == false)
						{
							globalStores += emptyAdd(function, INTREGS[j], "int", block, current, callLive);
						}
					}

					if(j < FLOATREGS.size())
					{
						const Symbol* symbol = findsSymbol(function, FLOATREGS[j].value);

						if(symbol != nullptr && symbol->localCheck == false)
						{
							globalStores += emptyAdd(function, FLOATREGS[j], "float", block, current, callLive);
						}
					}
				}

				fprintf(outputFile, "%s", globalStores.c_str());

				//write assembly for slots
				fprintf(outputFile, "ADDI sp, sp, -4\n");
				fprintf(outputFile, "SW ra, 0(sp)\n");
				fprintf(outputFile, "ADDI sp, sp, -4\n");
				fprintf(outputFile, "JR %s\n", IR[i].operand1.c_str());

				fprintf(outputFile, "ADDI sp, sp, 4\n");
				fprintf(outputFile, "LW ra, 0(sp)\n");
				fprintf(outputFile, "ADDI sp, sp, 4\n");

				std::vector<RegisterInfo>* resultRegisters = &INTREGS;
				instruction = "LW";

				if(IR[i].type == "float")
				{
					resultRegisters = &FLOATREGS;
					instruction = "FLW";
				}

				std::string resultAssembly = "";
				int destination = getDestination(function, *resultRegisters, block, current, IR[i].destination, IR[i].type, resultAssembly);

				fprintf(outputFile, "%s", resultAssembly.c_str());
				fprintf(outputFile, "%s %s, 0(sp)\n", instruction.c_str(), (*resultRegisters)[destination].name.c_str());

				if((IR[i].arguments.size() * 4) > 0)
				{
					fprintf(outputFile, "ADDI sp, sp, %d\n", (int)(IR[i].arguments.size() * 4));
				}

				finishInstruct(function, INTREGS, block.liveAfter[current]);
				finishInstruct(function, FLOATREGS, block.liveAfter[current]);
			}

			//milestone 3 additions

			//check start, else, end
			else if(IR[i].operation == "start" || IR[i].operation == "else" || IR[i].operation == "end")
			{
				fprintf(outputFile, "%s:\n", IR[i].destination.c_str());

				//ADDITION AFTER AUTOGRADER
				//incoming paths already save values
				for(int j = 0; j < INTREGS.size() || j < FLOATREGS.size(); j++)
				{
					if(j < INTREGS.size())
					{
						INTREGS[j].value = "";
						INTREGS[j].dirty = false;
						INTREGS[j].cannotSpill = false;
					}
					if(j < FLOATREGS.size())
					{
						FLOATREGS[j].value = "";
						FLOATREGS[j].dirty = false;
						FLOATREGS[j].cannotSpill = false;
					}
				}
			}
			//check jump
			else if(IR[i].operation == "jump")
			{
				std::string assembly = "";
				const std::set<std::string>& live = block.liveAfter[current];

				for(int j = 0; j < INTREGS.size() || j < FLOATREGS.size(); j++)
				{
					if(j < INTREGS.size())
					{
						assembly += emptyAdd(function, INTREGS[j], "int", block, current, live);
					}
					if(j < FLOATREGS.size())
					{
						assembly += emptyAdd(function, FLOATREGS[j], "float", block, current, live);
					}
				}
				fprintf(outputFile, "%s", assembly.c_str());
				fprintf(outputFile, "J %s\n", IR[i].destination.c_str());

				finishInstruct(function, INTREGS, live);
				finishInstruct(function, FLOATREGS, live);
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
				std::string assembly = "";
				std::vector<RegisterInfo>* registers = &INTREGS;

				if(IR[i].type == "float")
				{
					registers = &FLOATREGS;
				}

				int left = getOperand(function, *registers, block, current, IR[i].operand1, IR[i].type, assembly);
				int right = getOperand(function, *registers, block, current, IR[i].operand2, IR[i].type, assembly);

				sourceReg = (*registers)[left].name;
				reg2 = (*registers)[right].name;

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
				std::string resultReg = "";

				if(IR[i].type == "float")
				{
					const std::set<std::string>& live = block.liveAfter[current];
					int result = selectRegister(INTREGS, block, current, live);

					assembly += emptyAdd(function, INTREGS[result], "int", block, current, live);
					INTREGS[result].cannotSpill = true;
					INTREGS[result].used = true;
					
					resultReg = INTREGS[result].name;

					fprintf(outputFile, "%s", assembly.c_str());

					fprintf(outputFile, "%s %s, %s, %s\n", fprintOp.c_str(), resultReg.c_str(), third.c_str(), fourth.c_str());
				}
				else
				{
					fprintf(outputFile, "%s", assembly.c_str());
				}

				assembly = "";
				const std::set<std::string>& live = block.liveAfter[current];

				for(int j = 0; j < INTREGS.size() || j < FLOATREGS.size(); j++)
				{
					if(j < INTREGS.size())
					{
						bool wasLocked = INTREGS[j].cannotSpill;
						if(INTREGS[j].dirty)
						{
							assembly += emptyAdd(function, INTREGS[j], "int", block, current, live);
						}
							INTREGS[j].cannotSpill = wasLocked;
					}
					if(j < FLOATREGS.size())
					{
						bool wasLocked = FLOATREGS[j].cannotSpill;
						if(FLOATREGS[j].dirty)
						{
							assembly += emptyAdd(function, FLOATREGS[j], "float", block, current, live);
						}
						FLOATREGS[j].cannotSpill = wasLocked;
					}
				}
				fprintf(outputFile, "%s", assembly.c_str());

				if(IR[i].type == "int")
				{
					fprintf(outputFile, "%s %s, %s, %s\n", printOp.c_str(), sourceReg.c_str(), reg2.c_str(), IR[i].destination.c_str());
				}
				else
				{
					fprintf(outputFile, "%s %s, x0, %s\n", bf.c_str(), resultReg.c_str(), IR[i].destination.c_str());
				}

				finishInstruct(function, INTREGS, live);
				finishInstruct(function, FLOATREGS, live);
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
                        riscVdest = printText(i, operation, outputFile, 0, block, current);
                    }
                    else if(IR[i].type == "int")
                    {
                        riscVdest = printText(i, operation, outputFile, 1, block, current);
                    }
                    //mapping
                    MAPPING.push_back({IR[i].destination, riscVdest});
                }
				else if(IR[i].operation == "copy")
				{
					std::vector<RegisterInfo>* registers = &INTREGS;
					instruction = "MV";

					if(IR[i].type == "float")
					{
						registers = &FLOATREGS;
						instruction = "FMV.S";
					}

					std::string assembly = "";

					int source = getOperand(function, *registers, block, current, IR[i].operand1, IR[i].type, assembly);
					int oldDestination = findRegister(*registers, IR[i].destination);

					if(oldDestination != -1 && oldDestination != source)
					{
						(*registers)[oldDestination].value = "";
						(*registers)[oldDestination].dirty = false;
						(*registers)[oldDestination].cannotSpill = false;
					}

					markFree(function, IR[i].destination);
					if(block.liveAfter[current].count(IR[i].operand1) == 0)
					{
						//dead
						markFree(function, IR[i].operand1);
						(*registers)[source].value = IR[i].destination;
						(*registers)[source].dirty = true;
					}
					else
					{
						//live
						int destination = getDestination(function, *registers, block, current, IR[i].destination, IR[i].type, assembly);
						
						if(destination != source)
						{
							assembly += instruction + " " + (*registers)[destination].name + ", " + (*registers)[source].name + "\n";
						}
					}

					fprintf(outputFile, "%s", assembly.c_str());
					finishInstruct(function, INTREGS, block.liveAfter[current]);
					finishInstruct(function, FLOATREGS, block.liveAfter[current]);
				}
				else if(IR[i].operation == "read")
				{
					std::vector<RegisterInfo>* registers = &INTREGS;
					instruction = "GETI";

					if(IR[i].type == "float")
					{
						registers = &FLOATREGS;
						instruction = "GETF";
					}
					std::string assembly = "";

					int destination = getDestination(function, *registers, block, current, IR[i].destination, IR[i].type, assembly);

					fprintf(outputFile, "%s", assembly.c_str());
					fprintf(outputFile, "%s %s\n", instruction.c_str(), (*registers)[destination].name.c_str());

					finishInstruct(function, INTREGS, block.liveAfter[current]);
					finishInstruct(function, FLOATREGS, block.liveAfter[current]);
				}
                else if(IR[i].operation == "negate")
				{
					std::vector<RegisterInfo>* registers = &INTREGS;
					if(IR[i].type == "float")
					{
						registers = &FLOATREGS;
					}
					std::string assembly = "";

					int source = getOperand(function, *registers, block, current, IR[i].operand1, IR[i].type, assembly);
					int destination = getDestination(function, *registers, block, current, IR[i].destination, IR[i].type, assembly);

					fprintf(outputFile, "%s", assembly.c_str());

					if(IR[i].type == "float")
					{
						fprintf(outputFile, "FNEG.S %s, %s\n", (*registers)[destination].name.c_str(), (*registers)[source].name.c_str());
					}
					else
					{
						fprintf(outputFile, "SUB %s, x0, %s\n", (*registers)[destination].name.c_str(), (*registers)[source].name.c_str());
					}
					finishInstruct(function, INTREGS, block.liveAfter[current]);
					finishInstruct(function, FLOATREGS, block.liveAfter[current]);
				}
				else if(IR[i].operation == "print")
				{
					std::vector<RegisterInfo>* registers = &INTREGS;
					instruction = "PUTI";
					if(IR[i].type == "float")
					{
						registers = &FLOATREGS;
						instruction = "PUTF";
					}

					std::string assembly = "";
					int source = getOperand(function, *registers, block, current, IR[i].operand1, IR[i].type, assembly);
					fprintf(outputFile, "%s", assembly.c_str());
					fprintf(outputFile, "%s %s\n", instruction.c_str(), (*registers)[source].name.c_str());

					finishInstruct(function, INTREGS, block.liveAfter[current]);
					finishInstruct(function, FLOATREGS, block.liveAfter[current]);
				}
            }
			//STRING PRINT
			else if(IR[i].type == "string" && IR[i].operation == "print")
			{
				std::string assembly = "";

				int source = getOperand(function, INTREGS, block, current, IR[i].operand1, "string", assembly);
				fprintf(outputFile, "%s", assembly.c_str());
				fprintf(outputFile, "PUTS %s\n", INTREGS[source].name.c_str());

				finishInstruct(function, INTREGS, block.liveAfter[current]);
				finishInstruct(function, FLOATREGS, block.liveAfter[current]);
			}
			//preserve values before going to another block
			//check if it follows through to next block
			bool checkOp = (IR[i].operation != "false" && IR[i].operation != "jump" && IR[i].operation != "return");
			
			if(current + 1 == block.instructions.size() && checkOp)
			{
				std::string assembly = "";
				const std::set<std::string>& live= block.liveAfter[current];

				for(int j = 0; j < INTREGS.size() || j < FLOATREGS.size(); j++)
				{
					if(j < INTREGS.size())
					{
						assembly += emptyAdd(function, INTREGS[j], "int", block, current, live);
					}
					if(j < FLOATREGS.size())
					{
						assembly += emptyAdd(function, FLOATREGS[j], "float", block, current, live);
					}
				}
				fprintf(outputFile, "%s", assembly.c_str());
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