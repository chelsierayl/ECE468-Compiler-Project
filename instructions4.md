# Project Milestone 2

## Goal

The intended outcome for this milestone is to add support for function definitions and function calls.

## Background

Up until now, we have been working with a fairly simplified lanugage:

1. Only one function (main)
1. No local variables (all variables are global)
1. No type checking (we assume that all programs are correctly typed)

In this step, we will fix all of these shortcomings.

### Program Stack

While RISC-V provides a number of registers for passing arguments/returning values to/from functions, we are going to simplify our task for now by using the stack for everything.

To call a function, recall that the caller needs to:

1. Push the arguments for the function onto the stack
1. Allocate space for the return value on the stack
1. Save the (old) return address register `ra`
1. Call the function using the `JR callee:label` instruction

Dually, when returning, the caller needs to:

1. Restore the old return address into `ra`
1. Read the return value
1. Pop the arguments off the stack

When the callee is invoked, it needs to:

1. Save the old frame pointer `fp`
1. Update the frame pointer to point to where the old frame pointer is saved
1. Save any registers that this function writes to
1. Allocate space for local variables on the stack

When the callee returns:

1. Write the return value to the saved slot (in our calling convention, this is 8 bytes above the frame pointer)
1. Restore saved registers
1. De-allocate the frame (move the stack pointer to the frame pointer)
1. Return

In particular, inside the callee, the stack is set up as follows, assuming all values are 4 bytes:

```
...
[fp - 8] : second local variable
[fp - 4] : first local variable
[fp + 0] : old frame pointer
[fp + 4] : return address
[fp + 8] : return value
[fp + 12]: first parameter
[fp + 16]: second parameter
...

```

### Saving Registers

In a callee-saves calling convention, we need to save all the registers that the callee writes to in case the caller also needed to use them. The easiest way to do this is to keep track of which registers were allocated while generating the code for the function. Note that this has several implications:

- We do not know how many registers to save until all the code has been generated for the function. This means that the register save and restore code should be generated after the body of the function has been processed.
- Because we cannot generate register restore code until the function body has been processed, its not possible to know how to restore registers when generating code for a return statement. One easy way to deal with this problem is for the return statement to include a jump to a single block (a "footer") at the end of the function that performs steps 2--4 above.

### Symbol Table

Unlike global variables which have a fixed address in memory, local variables (including arguments) need to be accessed by offsets relative to the frame pointer, with negative offsets for function-local variables and positive offsets for arguments. This in particular means that your symbol table entries for local variables need to record not only the fact that the variable is local, but also its corresponding offset. When you load a variable into a register, you should check whether the variable is local or global, and generate code appropriately.

### Pushing, popping, loading, storing

Recall that the program stack grows _downward_ in addresses. The top of the stack is pointed to by the `sp` register.
RISC-V has no built-in push/pop instructions; instead:

- To push, write to the top of the stack and decrement the `sp` by the size of the thing you pushed.
- To pop, increment `sp` by the size of the thing you're popping and read from the new top of the stack.

Also, recall that the `LW` and `SW` instructions have the following syntax:

- `LW dest:reg, offset:imm(addr:reg)`
- `SW dest:reg, offset:imm(addr:reg)`

You can use the `offset` field to read local variables, by passing the offset of the variable, and `fp` as the address register. e.g.:

```
; Load the first local variable into t3
LW t3, -4(fp)
```

### Type checking

You may assume at all programs are well-typed, and in particular, that all functions are only ever called with the correct number and types of arguments. If you want to additionally implement typechecking, the provided test cases contain a directory called `type_error` with ill-typed programs that you can use to test your typechecker. The autograder will not test these.

## Instructions

Add support for function definitions and function calls to your compiler.
This probably entails:

- Adding function declarations/local variables/parameters to your symbol table
- Implementing lowering/codegen for `return` statements
- Implement support for function call statements
- Update your code generator to generate code for each function, not just main
- Emit header/footer blocks for each function that do the appropriate setup/teardown

You might find it easier to treat `main` as just another function, and just emit a "thunk" that invokes `main` and then halts:

```
.section .text
  MV fp, sp
  JR main
  HALT
main:
  ...
```

### Test cases

For this milestone you will be given all the testcases in advance (also attached), numbered `tests/test0.uC`-`tests/test9.uC`. Expected outputs are also provided as `outputs/test0.asm`-`outputs/test9.asm`.
As always, you are encouraged to write your own tests: Bugs you catch at this stage are much easier to fix than ones you catch two milestones later.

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
