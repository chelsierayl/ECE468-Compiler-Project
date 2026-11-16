# Project Milestone 2

## Goal

The intended outcome for this milestone is to add support for control flow structures to your compiler from Milestone 2; specifically, for `if`-statements and `while`-loops.

## Background

Risc-V provides 6 different conditional branch instructions for integers:

1. `BLT` for "branch if less than"
2. `BLE` for "branch if less than or equal to"
3. `BGT` for "branch if greater than"
4. `BGE` for "branch if greater than or equal to"
5. `BEQ` for "branch if equal to"
6. `BNE` for "branch if not equal to"

where each conditional branch instruction has the following syntax:

```
b[cc] lhs:reg, rhs:reg, label
```

Additionally, there is the unconditional jump instruction `J label`.

Note that Risc-V does _not_ provide conditional branch instructions for floating point; instead, it provides floating point comparison operators:

1. `FLT.S dest:reg, lhs:reg, rhs:reg` for `lhs < rhs ? 1 : 0`
2. `FLE.S dest:reg, lhs:reg, rhs:reg` for `lhs <= rhs ? 1 : 0`
3. `FEQ.S dest:reg, lhs:reg, rhs:reg` for `lhs == rhs ? 1 : 0`

These can be used in combination with integer branch instructions and the special register `x0` which always contains `0`, to branch on floating point comparisons; e.g.:

```
FLT.S t0, f0, f1
BNE t0, x0, L1
```

branches to `L1` if `f0 < f1`.

## Instructions

Add support for `if`-statements and `while`-loops to your MicroC compiler.
At a minimum, you will likely need to perform the following steps:

- Add AST nodes for both new control flow statements
- If you are lowering to some IR, add support for control flow to your IR (e.g. by adding jump/branch instructions)
- Figure out how to generate basic blocks from control flow statements, and figure out how to give each basic block a unique label
- Extend your "single basic block" lowering+codegen from Milestone 2 to work across multiple basic blocks, and wire these BB's up correctly with jumps

You are again encouraged, but not required, to first lower the AST to an intermediate representation (IR) before emitting assembly.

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
