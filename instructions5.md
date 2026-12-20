# Project Milestone 5

## Goal

The intended outcome for this milestone is to implement a register allocation pass in your compiler.

## Background

Up until now, we have been generating code for a simplified target with an unlimited number of registers (your instructions could use as many `t**` registers are you needed).

In this step, we will fix this shortcoming by performing _register allocation_, making sure that we only use the number of registers that 32-bit RISC-V naturally supports.

You may find the RISC-V [documentation](https://riscv.org//wp-content/uploads/2017/05/riscv-spec-v2.2.pdf) useful, especially the assembly documentation, on page 109.

### Intermediate Representation

While we do not prescibe exactly how you implement your IR (nor are you required to!) we _suggest_ some kind of three-address code where instructions can take as operands/destinations:

- Register operands as usual: `t0, t1, ...`
- Temporary variables: `$t0, $t1, ...`
- Floating point temporaries: `$f0, $f1, ...`
- Global/local variables: `$gx, $gy, ...`/`$l0, $l1, ...`
- Integer or floating point literals

Note that generating 3AC is substantially easier than generating assembly! You do not have to worry about l-values and r-values,
as you can just put a variable name in any operand position.

> If you would like to add additional operations to your 3AC to make your code generation life easier, you should feel free to do so.

**Converting 3AC to Assembly**

You should convert 3AC to assembly at the function level. Once you have generated 3AC for all the code in a function, you can make a
pass over that code to convert it to assembly. A simple _macro expansion_ approach to code generation converts each kind of 3AC into
one or more assembly instructions mechanically. For example:

`ADD $t1, $t2, $t3` would turn into: `ADD t1, t2, t3`

in assembly.

On the other hand, `ADD $l4, $t2, $t3` (add temporary 2 to temporary 3 and store the result in the local 4 up from the frame pointer) would convert into:

```
ADD t4, t2, t3
SW t4, 4(fp)
```

> Note how you can easily turn the 3AC operand for a local into an efficient store instruction!

More complicatedly, `ADD $gx, $gy, 7` might turn into:

```
LA t1, <address of y>
LW t2, 0(t1)
ADDI t3, t2, 7
LA t4, <address of x>
SW t3, 0(t4)
```

Note that the fact that we needed to load from `y` to perform the computation was implicit in the fact that it
is a source operand. There was no need for special r-value or l-value handling when generating 3AC, it's all
handled in the conversion to assembly.

> We also did a small optimization and used an ADDI instruction when one of the operands was a literal. You could have
> instead loaded `7` into another register.

Note that to perform macro expansion, we often need to use additional registers to hold things like addresses, loaded values,
etc. So how do we know what registers to use for that? A simple strategy is to put all temporary variables in their
correspondingly numbered register (so `$t7` goes to register `t7`, `$f2` goes to register `f2`, etc.), and then new
register you need just count up starting from the temporaries you've already allocated.

Another strategy is to set aside a handful of registers that you will always use for holding intermediate results during
macro expansion (how many do you need?).

> Note: you will never need to "remember" the names of these intermediate registers outside of the boundaries of any
> single 3AC operation, since the final result of any 3AC operation ends up in a local variable, a global variable, or
> a named temporary.

> Don't forget to account for the registers you use when generating register save and restore code in your functions!

But a better thing to do, because it will let you generate "real" RISC-V assembly, is to do _register allocation_.

### Register Allocation

We will perform register allocation to:

1. Make sure that we do not use more than the available registers on a "real" 32-bit RISC-V machine
2. Minimize the number of loads and stores we need to perform by trying to keep the values of variables
   in registers when possible.

**Local register allocation**

The easiest thing to do is perform _local_ register allocation, for each basic block independently.
Note that we need to make some conservative assumptions about live variables at the end of each
basic block. Because we have no information about the rest of the program (or even the rest of
the function), you should assume that all local variables and global variables are live at the end
of each basic block.

**Global register allocation**
For more preecision, you can implement a global liveness analysis (e.g. using the dataflow analysis framework we discussed in class); this can, e.g., tell you when a variable is no longer live-out of a basic block and doesn't need to be saved in a register.

**Register Allocation**

Perform register allocation for each basic block by walking _forward_ through the basic block and
generating assembly code for each 3AC operation, as described in the notes. You will need to create
a structure to track which registers hold which temporaries/variables, and which are "dirty" (holding a variable that has been mutated but not written back to memory yet).

Don't forget to generate stores for each live, dirty register at the end of the basic block.

> The register allocation algorithm we present gives you freedom to choose how to allocate
> registers for operands, and which registers to spill when necessary. You are free to
> choose whatever heuristic you like for this purpose.

**Which and How Many Registers**

We are generating code for a variant of 32-bit RISC-V, with floating point. The RISC-V assembly
manual lists which registers are available for what. Note, however, that our calling convention
passes all arguments and return values on the stack so, while RISC-V reserves some registers for
those purposes, you are free to use them. (Unless you optimized function code generation, in which
case you will need to adjust this).

The registers you have available to you _by default_ are:

1. Integer registers `x1` through `x8` with the
   execption of `x1` (the return address, also called `ra`), `x2` (the stack pointer, also called `sp`) and
   `x8` (the frame pointer, also called `fp`). Note that `x0` is hardwired to 0, so you cannot use it.
2. Floating point registers `f0` through `f8`.

Note that while the RISC-V specification allows for up to 32 of each type of register, the simulator for this step is artificially restricted to 8 of each.

## Instructions

Implement a register allocator.
This probably entails:

- Implementing an IR if you haven't already
- Writing a liveness analysis (I recommend just something local, but feel free to go above and beyond for better performance)
- Perform register allocation on the IR, or directly on the assembly (or some combination of both)

### Test cases

For this milestone you will be given all the testcases and expected in advance, attached.
As always, you are encouraged to write your own tests: Bugs you

If you are unsure about the syntax or semantics of any of the MicroC or RISC-V language features described above, the sample assembly outputs are very useful!

### Grading

Register allocation has both a correctness aspect and an optimization aspect. On the one hand, your generated
assembly should not use more registers than the machine provides (correctness). On the other hand, you need to
utilize the provided registers as many as possible, so you won't generate more memory accesses than necessary
(Optimization). In the grading of this step, we will evaluate both of these aspects according to the following
rules:

For each one of the tests included in the test set:

1. Your generated assembly will be checked against the reference output on the simulator with 8 registers, to ensure that your code correctly behaves as compared to reference. If your code fails this check, you won't receive any credits for this particular test.
2. The number of memory access instructions (`LW, SW, FLW, FSW, ...`) **executed during the simulation run**
   (Note that this means the actual runtime count, not the count in the asm file) will be collected for both
   your assembly output (denoted as `S`) and the reference output (denoted `R`). Then, your credits for this
   particular test would be adjusted by:

   ```(text)
     if S >= R: R/S * 80%
     if S < R: 80% + MIN(25%, 1 - S/R) / 25% * 20%
   ```

- The reference output and implementation are based on basic-block-only register allocation, without any liveness analysis. Thus we expect your implementation based on liveness to perform better in memory accesses.
- You will get full credit if you beat the reference memory performance by more than 25%.

Credits for each test cases are distributed evenly. After adjustment of performance, the credits will be accumulated together to reflect your total grades. Then the late submission penalties, if any, would be applied to produce your final grades for the step.

## What to submit

- A Makefile that provides at least the following targets:
  - `clean`: Prepare your submission for a clean build by removing any generated files
  - `compiler`: Builds the compiler (note even for Python users, this step will likely need to at least invoke `antlr` on your grammar).
- A `runme` script that takes two parameters:
  - The name of the input Micro-C file (e.g. `testN.uC`)
  - The name of the output file (e.g. `testN.asm`)

_Do not submit any binaries_. Your submission should only contain source files; no products of compilation.
