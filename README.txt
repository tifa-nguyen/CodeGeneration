CS 4280 P4: Code Generation
Due December 12, 2021

DESCRIPTION
	This program will take a file to parse and build a preorder tree based on a pre-defined BNF and lexical definition.
	During the parse and tree building process, the program will check static semantics assuming global scope through
	the use of a symbol table. The program will then generate a .asm file if the input file passes the static semantics
	check that can be ran on virtMach or at https://comp.umsl.edu/assembler/interpreter

USAGE
	1. Type 'make' to create the program, statSem.
	2. Type './statSem' to run the program.
	   a. Type './statSem [file]', where [file] is the optional argument containing the filename
	      to be parsed by the program.
	   b. File redirection can be used to open the contents of [file] by typing './statSem < [file]'.
	   c. If neither a or b are used, enter the file to open within the program.
	3. Type 'make clean' to remove the executables and object files, as well as temp.txt (if applicable) and any .asm files
	   that were generated.

ISSUES & COMMENTS
	- The P4 program is an exact copy of P3 with the code generation functionality added onto it.
	- On line 47 in testTree.c, there is a line of code commented out that will print the binary search tree using P2's
	  output specification using pre-order traversal. It was used for debugging purposes in P3 and can still be used for
	  debugging in P4 to help verify if the contents of the input files were properly parsed.
	- The above also includes the printing of keywords that were not previously stored, due to P2's instructions to only
	  store identifiers, numbers, and operators.
