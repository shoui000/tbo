#ifndef _BST_H
#define _BST_H

#include "item.h"

typedef struct bst BST;

BST* init_bst();

BST* insert_random_bst(BST *tree, Item data);
BST* insert_top_bst(BST *tree, Item data);
BST* insert_bst(BST *tree, Item data);

BST *balance_bst(BST *n);

int height_bst(BST* tree);
int size_bst(BST *tree);

void free_bst(BST* tree);

#endif
