# Project Milestone 2

## Goal

The intended outcome for this milestone is to build a compiler from a control-flow-free fragment of MicroC all the way to RISC-V.

## Background

### Source Syntax/Semantics

The fragment of MicroC you will be compiling in this milestone is similar to what we've been looking at in class; namely, it consists of:

- `int`, `float`, and `string` variables
- Integer and floating point arithmetic
- A `print(expr)` intrinsic that outputs an integer, float, or string, to stdout
- A `read(var)` intrinsic that reads an integer or flaot from stdin and writes it to a variable
- A single `main` function

A few quirks to note:

- Variable declarations are separated from assignment. e.g. you can't write:

  ```
  int a = 4;
  ```

  you have to write

  ```
  int a;
  a = 4;
  ```

- For right now, all variable declarations are in the _global_ scope, outside the `main` function. You will implement function-local variables in a later milestone.

### Target Syntax/Semantics

The target you are emitting assembly for is RISC-V, as defined by the simulator which you can find [here](https://github.com/milindkulkarni/RiscSim).

#### Instructions

While the implementation of the simulator should be used as the ground truth for any questions about syntax/semantics of the target language, the following are a handful of instructions you're most likely to find useful for this milestone:

- Arithmetic:
  - `ADD/SUB/MUL/DIV dest:reg, lhs:reg, rhs:reg`: Perform integer arithmetic on the values in `lhs` and `rhs` and store the result in `dest`
  - `ADDI/SUBI/MULI/DIVI dest:reg, lhs:reg, rhs:imm`: Perform integer arithmetic, using an immediate value for one of the operands instead of a register
  - `FADD.S/FSUB.S/FMUL.S/FDIV.S dest:reg, lhs:reg, rhs:reg`: Perform floating point arithmetic on the values in `lhs` and `rhs` and store the result in `dest`.
- I/O:
  - `PUTI/PUTF reg`: Output an integer or float contained in the register to stdout
  - `PUTS addr:reg`: Output a string starting at the address in the register to stdout
  - `GETI/GETF dest:reg`: Read an integer or float from stdin and store the result in the register
- Load values from memory -> register:
  - `LI reg, imm`: Load an immediate 32-bit integer into a register
  - `LA reg, addr`: Load a 32-bit address into a register (semantically equivalent to `LI`)
  - `FIMM.S reg, imm`: Load an immediate float into a register
  - `LW dest:reg, offset:imm(src:reg)`: Read an integer from memory starting at `offset` bytes after the address in `src`, and load it in `dest` (i.e., `dest = *(src + offset)`)
  - `FLW dest:reg, offset:imm(src:reg)`: Same as `LW` but load a float instead
- Store values from register -> memory:
  - `SW src:reg, offset:imm(dest:reg)`: Write the 32-bit integer in `src` into memory `offset` bytes after the address in `dest` (i.e. `*(dest + offset) = src`)
  - `FSW`: Same as `SW` but write a float instead
- `HALT`: Terminate the program

For now, the simulator will provide an unbounded number of "temporary" registers: `t0, t1, ...` for integers and `f0, f1, ...` for floating point values.

#### Globals

While you will later deal with local variables that live on the stack (and even later, objects that live on the heap), for now all variables are global:

- Global integer and float variables live in memory addresses `0x20000000` to `0x30000000`. This memory starts uninitialized until you write to it. All integer and float variables are 32-bit (and thus take up 4 bytes).
- Global strings live in memory addresses `0x10000000` to `0x1fffffff` and must start initialized and be constant for their entire lifetime. All memory accesses are word-aligned, so the address of a string should always be a multiple of 4.

For example, in the following program:

```
int a;
float b;
string c = "Hello";
string d = "Goodbye";

int main() { ... }
```

`a` might live at `0x20000000`, `b` at `0x20000004`, `c` at `0x10000000`, and `d` at `0x10000008`.
Note that `d` cannot start at `0x10000005` since it must be word-aligned.

#### Structure

Your assembly program will have two segments: `.text` containing your executable code, and `.strings` containing initialized string constants.
The program above might therefore emit the following:

```
.section .text
main:
  ...
  ...

.section .strings
  0x10000000 "Hello"
  0x10000008 "Goodbye"
```

#### Example

Consider the following simple program:

```
int a;
string hello = "Hello";

int main() {
  a = 4;
  print(a * 6);
  print(hello);
}
```

My implementation generates code like this, annotated to explain what's going on:

```
.section .text
main:
  ; a = 4
  LA t0, 0x20000000 ; Load the address of "a"
  LI t1, 4          ; Load an immediate "4"
  SW t1, 0(t0)      ; Write a "4" to the address of "a"

  ; print(a * 6)
  LA t2, 0x20000000 ; Load the address of "a"
  LW t3, 0(t2)      ; Load from the address of "a" and put the value into t3
  LI t4, 6          ; Load an immediate "6" into t4
  ; Note this could also be achieved with "MULI t5, t3, 6"
  MUL t5, t3, t4    ; Put "a * 6" into t5
  PUTI t5           ; Print the value of a * 6

  ; print(hello)
  LI t6, 0x10000000 ; Load the address of the string "Hello"
  PUTS t6           ; Print the string

  HALT

.section .strings
  0x10000000 "Hello"
```

### Symbol Tables

Remember that at some point, either during parsing or after constructing your AST, you need to build a symbol table tracking all the variable declarations.
Your symbol table should at least keep track of:

- The name of the variable
- The type of the variable (`int`/`float`/`string`)
- The _address_ of the variable
- If its a string, the constant value to which its initialized

Before generating code, remember to perform _symbol resolution_ to associate each occurence of an identifier with its entry in the symbol table so you know e.g. what address to load from/store to when reading/writing a variable.
_When_ generating code, you can additionally use the string entries in your symbol table to populate the `.strings` section of the assembly file.

## Instructions

Implement a compiler that lowers the fragment of MicroC described above into RISC-V.
At a minimum, you will likely need to perform the following steps:

- Augment your grammar with semantic actions to build an AST (and maybe generate the symbol table)
- Perform symbol resolution on the AST to associate identifiers with their corresponding entries
- Lower the body of the `main` function in the AST to RISC-V assembly, as described above.
- Populate the `.strings` section with entries from your symbol table

You are encouraged, but not required, to first lower the AST to an intermediate representation (IR) before emitting assembly.

### Test cases

For this milestone you will be given all the testcases in advance (also attached), numbered `tests/test0.uC`-`tests/test10.uC`. Expected outputs are also provided as `outputs/test0.asm`-`outputs/test10.asm`.
That being said, you are encouraged to write your own tests: Bugs you catch at this stage are much easier to fix than ones you catch two milestones later.

If you are unsure about the syntax or semantics of any of the MicroC or RISC-V language features described above, the sample assembly outputs are very useful!

### Grading

The assembly your compiler outputs does _not_ need to exactly match the samples provided.
Instead, the autograder will run your program in the simulator and ensure that the code you generate is _functionally equivalent_ to the samples.

## What to submit

- A Makefile that provides at least the following targets:
  - `clean`: Prepare your submission for a clean build by removing any generated files
  - `compiler`: Builds the compiler (note even for Python users, this step will likely need to at least invoke `antlr` on your grammar).
- A `runme` script that takes two parameters:
  - The name of the input Micro-C file (e.g. `testN.uC`)
  - The name of the output file (e.g. `testN.asm`)
