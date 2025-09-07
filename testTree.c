//testTree.c
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include "token.h"
#include "testTree.h"

static const char *output = NULL;
static Symbol *headptr = NULL;
static Symbol *tailptr = NULL;
static int largestID;
static int currentID;
static int tempVarCount;
static char idNum[MAX_TOKEN_LENGTH];
bool isError = false;

/* This function prints a parse tree using preorder traversal */
void testSemantics(node_t *root) {
	/* Initialize global variables */
	largestID = 0;
	currentID = 0;
	idNum[0] = '\0';

	int i = 1;
	traversePreOrder(root, i);

	if (isError == false) {
		printf("Symbol Table:\n");
		printSymbolTable();
	}
	else if (isError == true) {
		exit(1);
	}
}

/* This function traverses the parse tree in preorder traversal */
void traversePreOrder(node_t *root, int level) {
	/* If the node is empty, return to previous level */
	if (root == NULL) {
		return;
	}
	
	/* Output contents of node from tree traversal
	 * Requirement in P2, debugging only for P3.
	 * In P4: Added tokenkey1 and tokenkey2 to print Keywords if available */
	//printf("%*c%c: %s %s %s %s\n", level * 2, ' ', root->label, root->tokenkey1.string, root->token1.string, root->token2.string, root->tokenkey2.string);

	/* If visiting <S> and nonterminal <R> is an identifier, print an error */
	if(root->label == 'S') {
		if(root->child1->token1.type == IDTk) {
			printf("SEMANTICS ERROR:\n");
			printf("\tINVALID: \"%s\" (line %d) is not a number.\n", root->child1->token1.string, root->child1->token1.line);
			isError = true;
		}
	}

	/* If visiting <X> and there is an identifier token, insert into symbol table */
	if (root->label == 'X') {
		if ((insert(root->token1.string)) != 0) {
			printf("SEMANTICS ERROR:\n");
			printf("\tREDEFINED: \"%s\" (line %d) was previously defined.\n", root->token1.string, root->token1.line);
			isError = true;
		}
	}
	/* If not in <X> and an identifier token is found, verify if it is in the symbol table */
	else {
		if (root->token1.type == IDTk) {
			bool isThere = verify(root->token1.string);
			if (isThere == false) {
				printf("SEMANTICS ERROR:\n");
				printf("\tUNDEFINED: \"%s\" (line %d) was not previously defined.\n", root->token1.string, root->token1.line);
				isError = true;
			}
		}
		else if (root->token2.type == IDTk) {
			bool isThere = verify(root->token2.string);
			if (isThere == false) {
				printf("SEMANTICS ERROR:\n");
				printf("\tUNDEFINED: \"%s\" (line %d) was not previously defined.\n", root->token2.string, root->token2.line);
				isError = true;
			}
		}
	}

	/* Continue tree traversal */
	traversePreOrder(root->child1, level + 1);
	traversePreOrder(root->child2, level + 1);
	traversePreOrder(root->child3, level + 1);
	traversePreOrder(root->child4, level + 1);
}

/* This function prints the symbol table */
void printSymbolTable() {
	Symbol *tempNode = copyTable(headptr);
	while (tempNode != NULL) {
		printf("\t%s\n", tempNode->string);
		tempNode = tempNode->next;
	}
}

/* This function inserts the Identifier string value into the symbol table */
int insert(char *string) {
	bool isThere = verify(string);
	/* If the string is not in the symbol table, insert the string */
	if (isThere == false) {
		/* Create temporary newnode and allocate memory */
		Symbol *newnode;
		if ((newnode =(Symbol *)malloc(sizeof(Symbol))) == NULL) {
			printf("SEMANTICS ERROR: Newnode is NULL.\n");
			exit(1);
		}
		/* Test for identifiers to have increasing numbers at the end of the string. Print error and exit if it fails */
		if ((testID(string)) == false) {
			printf("SEMANTICS ERROR: Identifiers ending in numbers must be greater than previously defined identifiers ending in numbers.\n");
			exit(1);
		}

		/* Copy string to symbol table */
		strcpy(newnode->string, string);
		newnode->next = NULL;
		/* If the symbol table is empty, insert newnode as first item */
		if (headptr == NULL) {
			headptr = newnode;
		}
		/* Else, insert newnode as the next node in the list */
		else {
			tailptr->next = newnode;
		}
		tailptr = newnode;
		return 0;
	}
	/* If the string is already in the symbol table, return 1 for error handling */
	else {
		return 1;
	}
}

/* This function verifies if a specific Identifier string value already exists in the symbol table */
bool verify(char *string) {
	bool isThere = false;
	/* Make copy of symbol table for traversal */
	Symbol *newnode = copyTable(headptr);
	/* Traverse the tree and compare the string with the symbol list. Return true if strcmp is true */
	while (newnode != NULL) {
		if (strcmp(string, newnode->string) == 0) {
			isThere = true;
			break;
		}
		newnode = newnode->next;
	}
	return isThere;
}

/* This function tests for identifiers to have increasing numbers at the end of the string */
bool testID(char *string) {
	bool flag;
	int i;
	int j;
	int k = 0;
	
	/* Read through string and check if character is digit or alpha */
	for (i = 0; i < sizeof(string); i++) {
		/* If character is digit, write to idNum array and increment k count */
		if (isdigit(string[i])) {
			idNum[k] = string[i];
			k++;	
		}
		/* Else if character is alpha, clear idNum array and reset k count to 0 */
		else if (isalpha(string[i])) {
			for (j = 0; j < sizeof(idNum); j++) {
				idNum[j] = '\0';
			}
			k = 0;
		}
	}
	
	/* Set idNum as integer to currentID */
	currentID = atoi(idNum);

	/* Check value of currentID to largestID */
	/* If the identifier does not end in a number, return true */
	if (currentID == 0) {
		flag = true;
	}
	/* If the current ID is greater than the number of the last identifier,
	 * return true and set the new largest ID */
	else if (currentID > largestID) {
		largestID = currentID;
		currentID = 0;
		flag = true;
	}
	/* If the current ID is less than or equal to the number of the last identifier,
	 * return false */
	else if (currentID <= largestID) {
		flag = false;
	}

	/* Clear idNum array */
	for (j = 0; j < sizeof(idNum); j++) {
		idNum[j] = '\0';
	}

	return flag;
}

/* This function copies the current symbol table and returns the copy to the caller */
Symbol *copyTable(Symbol *head) {
	Symbol *newnode;
	if (head == NULL) {
		return NULL;
	}
	else {
		if ((newnode = (Symbol *)malloc(sizeof(Symbol))) == NULL) {
			printf("SEMANTICS ERROR: Newnode is NULL.\n");
			exit(1);
		}
		strcpy(newnode->string, head->string);
		newnode->next = copyTable(head->next);
	}
	return newnode;
}

/* This function handles the code generation and writes to a .asm file */
void makeCode(node_t *root, const char *out) {
	/* Initialize global variables */
	output = out;
	tempVarCount = 1;

	/* Read contents of container and translate to .asm code */
	int i = 1;
	readCode(root, i);
}

/* This function traverses the container, formats the contents, and writes to a .asm file */
void readCode(node_t *root, int level) {
	/* If the node is empty, return to previous level */
	if (root == NULL) {
		return;
	}

	/* Check the contents of the node and write to .asm file */
	int msgSize = sizeof(char *) * 128;
	char *codeMsg = (char *)malloc(msgSize);
	if (root->label == 'S') {						/* <S> */
		/* Traverse the tree */
		readCode(root->child1, level + 1);
		readCode(root->child2, level + 1);
		/* After traversals, write STOP and set variables to 0 */
		snprintf(codeMsg, msgSize, "STOP\n");
		writeCode(codeMsg);
		if (tempVarCount > 1) {
			int i;
			for (i = 1; i < tempVarCount; i++) {
				snprintf(codeMsg, msgSize, "t%d 0\n", i);
				writeCode(codeMsg);
			}
		}
		if (headptr != NULL) {
			Symbol *tempTable = copyTable(headptr);
			while (tempTable != NULL) {
				snprintf(codeMsg, msgSize, "%s 0\n", tempTable->string);
				writeCode(codeMsg);
				tempTable = tempTable->next;
			}
		}
		return;
		
	}
	else if (root->label == 'B') {						/* <B> */
		readCode(root->child1, level + 1);
		readCode(root->child2, level + 1);
		readCode(root->child3, level + 1);
		return;
	}
	else if (root->label == 'X') {						/* <X> */
		if (root->tokenkey1.type == VarTk) {
			snprintf(codeMsg, msgSize, "LOAD 0\n");
			writeCode(codeMsg);
			snprintf(codeMsg, msgSize, "STORE %s\n", root->token1.string);
			writeCode(codeMsg);
			readCode(root->child1, level + 1);
			return;
		}
		else {
			return;
		}
		
	}
	else if (root->label == 'U') {						/* <U> */
		readCode(root->child1, level + 1);
		readCode(root->child2, level + 1);
		return;

	}
	else if (root->label == 'M') {						/* <M> */
		if (root->token1.type == ADDTk) {
			snprintf(codeMsg, msgSize, "LOAD ");
			writeCode(codeMsg);
			readCode(root->child1, level + 1);
			snprintf(codeMsg, msgSize, "ADD ");
			readCode(root->child2, level + 1);
			return;
		}
		else if (root->token1.type == XORTk) {
			snprintf(codeMsg, msgSize, "LOAD ");
			writeCode(codeMsg);
			readCode(root->child1, level + 1);
			snprintf(codeMsg, msgSize, "MULT ");
			readCode(root->child2, level + 1);
			return;
		}
		else {
			readCode(root->child1, level + 1);
			return;
		}
	}
	else if (root->label == 'H') {						/* <H> */
		if (root->token1.type == PREPROCTk) {
			readCode(root->child1, level + 1);
			snprintf(codeMsg, msgSize, "SUB 1\n");
			writeCode(codeMsg);
			return;
		}
		else {
			readCode(root->child1, level + 1);
			return;
		}
	}
	else if (root->label == 'R') {						/* <R> */
		if (root->token1.type == NUMTk) {
			if (level == 2) {
				snprintf(codeMsg, msgSize, "LOAD %s\n", root->token1.string);
				writeCode(codeMsg);
				snprintf(codeMsg, msgSize, "STORE t%d\n", tempVarCount);
				writeCode(codeMsg);
				snprintf(codeMsg, msgSize, "WRITE t%d\n", tempVarCount);
				writeCode(codeMsg);
				tempVarCount++;
				return;
			}
			else {
				snprintf(codeMsg, msgSize, "%s\n", root->token1.string);
				writeCode(codeMsg);
				return;
			}
		}
		if (root->token1.type == IDTk) {
			snprintf(codeMsg, msgSize, "%s\n", root->token1.string);
			writeCode(codeMsg);
			return;
		}
	}
	else if (root->label == 'C') {						/* <C> */
		readCode(root->child1, level + 1);
		return;
	}
	else if (root->label == 'A') {						/* <A> */
		if (root->token1.type == IDTk) {
			snprintf(codeMsg, msgSize, "READ t%d\n", tempVarCount);
			writeCode(codeMsg);
			tempVarCount++;
			snprintf(codeMsg, msgSize, "COPY %s t%d\n", root->token1.string, tempVarCount - 1);
			writeCode(codeMsg);
			return;
		}
		else if (root->token1.type == NUMTk) {
			snprintf(codeMsg, msgSize, "LOAD %s\n", root->token1.string);
			writeCode(codeMsg);
			return;
		}
	}
	else if (root->label == 'W') {						/* <W> */
		snprintf(codeMsg, msgSize, "WRITE ");
		writeCode(codeMsg);
		readCode(root->child1, level + 1);
		if (root->token1.type == IDTk) {
			snprintf(codeMsg, msgSize, "WRITE %s\n", root->token1.string);
			writeCode(codeMsg);
			readCode(root->child1, level + 1);
			return;
		}
		else if (root->token1.type == NUMTk) {
			readCode(root->child1, level + 1);
			snprintf(codeMsg, msgSize, "STORE t%d\n", tempVarCount);
			writeCode(codeMsg);
			tempVarCount++;
			snprintf(codeMsg, msgSize, "WRITE t%d\n", tempVarCount - 1);
			writeCode(codeMsg);
			return;
		}
		return;
	}
	else if (root->label == 'I') {						/* <I> */
		readCode(root->child1, level + 1);
		snprintf(codeMsg, msgSize, "STORE t%d\n", tempVarCount);
		writeCode(codeMsg);
		tempVarCount++;
		readCode(root->child3, level + 1);
		snprintf(codeMsg, msgSize, "STORE t%d\n", tempVarCount);
		writeCode(codeMsg);
		tempVarCount++;
		snprintf(codeMsg, msgSize, "LOAD t%d\n", tempVarCount - 2);
		writeCode(codeMsg);
		snprintf(codeMsg, msgSize, "SUB t%d\n", tempVarCount - 1);
		writeCode(codeMsg);
		readCode(root->child2, level + 1);
		readCode(root->child4, level + 1);
		snprintf(codeMsg, msgSize, "Loop: NOOP\n");
		writeCode(codeMsg);
		return;
	}
	else if (root->label == 'G') {						/* <G> */
		snprintf(codeMsg, msgSize, "Start: ");
		writeCode(codeMsg);
		readCode(root->child1, level + 1);
		snprintf(codeMsg, msgSize, "STORE t%d\n", tempVarCount);
		writeCode(codeMsg);
		tempVarCount++;
		readCode(root->child3, level + 1);
		snprintf(codeMsg, msgSize, "STORE t%d\n", tempVarCount);
		writeCode(codeMsg);
		tempVarCount++;
		snprintf(codeMsg, msgSize, "LOAD t%d\n", tempVarCount - 2);
		writeCode(codeMsg);
		snprintf(codeMsg, msgSize, "SUB t%d\n", tempVarCount - 1);
		writeCode(codeMsg);
		readCode(root->child2, level + 1);
		readCode(root->child4, level + 1);
		snprintf(codeMsg, msgSize, "BR Start\n");
		writeCode(codeMsg);
		snprintf(codeMsg, msgSize, "Loop: NOOP\n");
		writeCode(codeMsg);
		return;

	}
	else if (root->label == 'E') {						/* <E> */
		readCode(root->child1, level + 1);
		snprintf(codeMsg, msgSize, "STORE %s\n", root->token1.string);
		writeCode(codeMsg);
		return;
	}
	else if (root->label == 'D') {						/* <D> */
		snprintf(codeMsg, msgSize, "LOAD 1\n");
		writeCode(codeMsg);
		snprintf(codeMsg, msgSize, "STORE %s\n", root->token1.string);
		writeCode(codeMsg);
		return;
	}
	else if (root->label == 'F') {						/* <F> */
		snprintf(codeMsg, msgSize, "LOAD %s\n", root->token1.string);
		writeCode(codeMsg);
		snprintf(codeMsg, msgSize, "ADD 1\n");
		writeCode(codeMsg);
		snprintf(codeMsg, msgSize, "STORE %s\n", root->token1.string);
		writeCode(codeMsg);
		return;
	}
	else if (root->label == 'Z') {						/* <Z> */
		if (root->token1.type == RELATETk) {
			snprintf(codeMsg, msgSize, "BRZPOS Loop\n");
			writeCode(codeMsg);
			return;
		}
		else if (root->token1.type == ASSIGNTk) {
			snprintf(codeMsg, msgSize, "BRNEG Loop\n");
			writeCode(codeMsg);
			return;
		}
	}

	/* Free memory allocated to codeMsg */
	free(codeMsg);
}

/* This function handles writing code to output .asm file */
void writeCode(const char *msg) {
	FILE *fptr = fopen(output, "a");
	if (fptr != NULL) {
		fprintf(fptr, "%s", msg);
		fclose(fptr);
	}
}
