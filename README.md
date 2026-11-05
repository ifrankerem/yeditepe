# Yeditepe University — Computer Engineering Coursework

Assignments, lab work and exam practice by [İrfan Kerem Arslan](https://github.com/ifrankerem), organized by course. The repository contains C, C++, Java, Verilog and Motorola 6800 assembly exercises.

## Courses

| Folder | Focus | Contents |
| --- | --- | --- |
| [cse114](cse114/) | Programming in C | Homework, lab exercises and past exam solutions covering functions, loops, arrays and other programming fundamentals. |
| [cse211](cse211/) | Data structures in C++ | Linked lists, stacks, queues and graphs; examples, practice labs and a quiz practice suite with exercise subjects and tests. |
| [cse212](cse212/) | Software development methodologies in Java | Eight homework stages of an inventory and ordering application, including inheritance, services, exceptions, file input and a Swing interface. |
| [cse224](cse224/) | Digital design in Verilog | Vivado projects for an 8-bit two's complement circuit and enabled 1-to-2 / 2-to-4 decoders, with testbenches and FPGA pin constraints. |
| [cse232](cse232/) | Motorola 6800 assembly | Three prelab solution sets covering arithmetic, indexed addressing, loops, subroutines and machine code. |

## Working with the exercises

Exercises are independent; there is no repository-wide build. Run commands from the repository root unless a block changes directory. Compile each homework separately because different assignments reuse class and file names.

### C — CSE114

Requires a C compiler such as GCC. For example:

```sh
gcc -Wall -Wextra cse114/hw1/irfankerem_arslan.c -o /tmp/cse114-hw1
/tmp/cse114-hw1
```

### C++ — CSE211

The example and practice lab folders include Makefiles. Select the exercise through `FILE`:

```sh
cd cse211/lab1
make FILE=q1
./q1
```

The [quiz practice guide](cse211/quiz/README.md) describes the exercise sequence, restrictions and grading commands. The grader uses Bash, a C++17 compiler and `timeout`; Valgrind enables memory checks when installed.

```sh
cd cse211/quiz
./grade.sh ex00
```

Some exercises intentionally have no submitted solution yet; the grader reports those as missing.

### Java — CSE212

Requires a JDK. The first homework provides a console entry point:

```sh
cd cse212/homework1
javac *.java
java InventoryTest
```

For the final homework, compile the files in `cse212/homework8` and run `java Menu`. Its Swing interface requires a graphical desktop. Earlier homework versions may use local input files; run them from their own folders.

### Verilog — CSE224

The checked-in projects were saved with Vivado 2025.2 and target the `xc7a100tcsg324-1` FPGA with Nexys 4 DDR pin mappings.

| Lab | Project | Simulation tops |
| --- | --- | --- |
| Lab 1 | [lab1.xpr](cse224/lab1/lab1/lab1.xpr) | `twos_complement_tb` |
| Lab 2 | [project_2.xpr](cse224/lab2/project_2/project_2.xpr) | `Decoder1to2_tb`, `Decoder2to4_tb` |

Open the corresponding `.xpr` in Vivado and select the desired testbench as the simulation top. Source files, testbenches and `.xdc` constraints are kept under each project's `.srcs` directory. Generated simulation, synthesis and implementation data is ignored and must be regenerated locally.

### Assembly — CSE232

See the [CSE232 guide](cse232/README.md). Each task in a `prelab*/cozumler.txt` file is a separate program for the course's Motorola 6800 simulator. Expected memory values are documented beside the tasks. Obtain the simulator separately.

## Repository contents

Source code, project definitions, exercise subjects, text inputs and tests are versioned. Course PDFs, office documents, slide decks, archives and executable installers are ignored and kept locally. These materials are not included in a fresh clone.

This is a coursework archive for learning and reference; exercises are not presented as production software or a complete set of solutions.
