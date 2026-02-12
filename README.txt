CS 4280 P4: Code Generation
Due December 12, 2021

DESCRIPTION
    This program parses an input file and builds a preorder tree based on a predefined BNF and lexical definition.
    During the parsing and tree-building process, the program performs static semantics checks under the assumption
    of global scope using a symbol table.

    If the input passes all static semantics checks, the program generates a .asm file that can be executed on
    virtMach or at https://comp.umsl.edu/assembler/interpreter.

USAGE
    1. Type 'make' to compile the program, statSem.
    2. Run the program with one of the following methods:
       a. './statSem [file]' — parses the specified file.
       b. './statSem < [file]' — uses file redirection to parse input.
       c. './statSem' — prompts for the filename during execution.
    3. Type 'make clean' to remove executables, object files, temporary files (temp.txt),
       and any generated .asm files.

SUPPLEMENTAL NOTES
    1. The four test files were created using sample inputs provided in the project instructions,
       each with matching expected outputs.
    2. The generated code follows the virtMach language guidelines provided for this project.

GRAMMAR SEMANTICS
    Delimiters:
        . ; [ ] : &
        Code, Begin, End

    Operators:
        :<   is the same as standard less than symbol (<)
        :=   is the same as greater than or equal to (>=)
        #    is a decrement operator. It reduces the value by one
             - Number may be immediate or stored at location indicated by identifier
        +    is the same as standard plus sign
        ^    means multiply the two numbers together

    Note:
        - Operators have no precedence and are applied from left to right.
          Example: 3 + 2 ^ 4 = 20

    When executing ‘S -> Code R B’:
        - If ‘R’ is a number, write it out then proceed to ‘B’
        - If ‘R’ is an identifier, a static semantics error should have been thrown

    ‘Var Identifier .’
        - Allocates memory for the given identifier and initializes its value to zero

    ‘Let Identifier M’
        - Assigns the value of M to the given identifier

    ‘If [ M Z M ] B’
        - Execute B if and only if (M Z M) is true

    ‘Repeat [ M Z M ] C’
        - Repeat C until (M Z M) is false

    ‘See Number’
        - Load the number into the ACCumulator

    ‘See Identifier’
        - Read in an integer and copy the value to the given identifier

    ‘Scribe Number’
        - Write out the number to the monitor

    ‘Scribe Identifier’
        - Write out the value of the given identifier to the monitor

    ‘Mark Identifier’
        - Set the given identifier’s value to -1

    ‘Hop Identifier’
        - Add 1 to the value for the given identifier

PROGRAM FORMAT

Each Line
    - Independent and self-contained
        • May be blank
        • A complete instruction
        • A complete storage directive
    - All delimiters are whitespace

Instruction
    - For an accumulator machine (ACC register) except for COPY
    - Format: [Label:] XXX arguments
        • XXX is the reserved instruction name (uppercase)
        • Arguments separated by spaces

Storage Directive
    - Format: XXX val
        • XXX is the variable/storage name
        • val is the initial value (signed 2-byte integer)

Names
    - Instruction names are uppercase
    - Variables start with a letter, followed by letters or digits (up to 8 characters)

Numbers
    - Stored as 2’s complement signed 2-byte integers
    - Valid range: –32,768 to +32,767

INSTRUCTION SET
    Instruction  (# arg, meaning)
    BR           (1, Jump to arg)
    BRNEG        (1,  Jump if ACC < 0)
    BRZNEG       (1,  Jump if ACC <= 0)
    BRPOS        (1,  Jump if ACC > 0)
    BRZPOS       (1,  Jump if ACC >= 0)
    BRZERO       (1,  Jump if ACC == 0)
    COPY         (2,  arg1 = arg2)
    ADD          (1,  ACC = ACC + arg)
    SUB          (1,  ACC = ACC - arg)
    DIV          (1,  ACC = ACC / arg)
    MULT         (1,  ACC = ACC * arg)
    READ         (1,  arg = input integer)
    WRITE        (1,  Output arg as integer)
    STOP         (0,  Stop program)
    STORE        (1,  arg = ACC)
    LOAD         (1,  ACC = arg)
    NOOP         (0,  No operation)

IMMEDIATE VALUES
    The following instructions can take either a variable or an immediate value
    (positive or negative 2-byte integer):
    ADD, DIV, MULT, WRITE, LOAD, SUB

STACK OPERATIONS
    Instruction  (# arg, meaning)
    PUSH         (0,  tos++) - reserve storage
    POP          (0,  tos--) - delete storage
    STACKW       (1,  stack[tos - arg] = ACC)
    STACKR       (1,  ACC = stack[tos - arg])

Notes:
    - PUSH and POP are the only means to allocate/deallocate automatic storage.
    - STACKW and STACKR n provide random access to stack elements.
    - n must be a non-negative number.
    - The stack is accessed relative to the top of stack (TOS),
      which points to the topmost element.

SEMANTICS
    Execution begins at the first line and continues sequentially until the STOP
    instruction is encountered.

INVOCATION
    > virtMach           // Read from standard input
    > virtMach file.asm  // Read from file
