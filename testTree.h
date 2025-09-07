// testTree.h
#ifndef TESTTREE_H
#define TESTTREE_H

#include <stdbool.h>

void testSemantics(node_t *);
void traversePreOrder(node_t *, int);
void printSymbolTable(void);
int insert(char *);
bool verify(char *);
bool testID(char *);
Symbol *copyTable(Symbol *);
void makeCode(node_t *, const char *);
void readCode(node_t *, int);
void writeCode(const char *);

#endif
