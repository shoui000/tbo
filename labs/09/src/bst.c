#include "bst.h"

#include <stdlib.h>

struct bst {
  Item e;
  BST* left;
  BST* right;
	int size;
};

BST* init_bst() {
  return NULL;
}

static BST *rotate_right(BST *n) {
	BST *t = n->left;
	n->left = t->right;
	t->right = n;

	n->size = size_bst(n->left) + size_bst(n->right) + 1;
	t->size = size_bst(t->left) + size_bst(t->right) + 1;

	return t;
}

static BST *rotate_left(BST *n) {
	BST *t = n->right;
	n->right = t->left;
	t->left = n;

	n->size = size_bst(n->left) + size_bst(n->right) + 1;
	t->size = size_bst(t->left) + size_bst(t->right) + 1;

	return t;
}

BST *partition(BST *n, int k) {
	if (size_bst(n->left) > k) {
		n->left = partition(n->left, k);
		n = rotate_right(n);
	} else if (size_bst(n->left) < k) {
		n->right = partition(n->right, k - size_bst(n->left) - 1);
		n = rotate_left(n);
	}

	return n;
}

BST *balance_bst(BST *n) {
	if (size_bst(n) < 2) return n;

	n = partition(n, size_bst(n) / 2);
	n->left = balance_bst(n->left);
	n->right = balance_bst(n->right);

	return n;
}

int size_bst(BST *tree) {
	if (tree == NULL) return 0;

	return tree->size;
}

BST* insert_random_bst(BST *tree, Item data) {
	if (tree == NULL) {
		BST *n = malloc(sizeof(struct bst));
		n->e = data;
		n->left = n->right = NULL;
		n->size = 1;

		return n;
	}

	if (rand() % (size_bst(tree) + 1) == 0) {
		return insert_top_bst(tree, data);
	} else if (less(data, tree->e)) {
		tree->left = insert_random_bst(tree->left, data);
	} else if (less(tree->e, data)) {
		tree->right = insert_random_bst(tree->right, data);
	}

	tree->size = size_bst(tree->left) + size_bst(tree->right) + 1;

	return tree;
}

BST* insert_top_bst(BST *tree, Item data) {
	if (tree == NULL) {
		BST *n = malloc(sizeof(struct bst));
		n->e = data;
		n->left = n->right = NULL;
		n->size = 1;

		return n;
	}

	if (less(data, tree->e)) {
		tree->left = insert_top_bst(tree->left, data);
		tree = rotate_right(tree);
	} else if (less(tree->e, data)) {
		tree->right = insert_top_bst(tree->right, data);
		tree = rotate_left(tree);
	}

	tree->size = size_bst(tree->left) + size_bst(tree->right) + 1;

	return tree;
}

BST* insert_bst(BST *tree, Item data) {
	if (tree == NULL) {
		BST *n = malloc(sizeof(struct bst));
		n->e = data;
		n->left = n->right = NULL;
		n->size = 1;

		return n;
	}

	if (less(data, tree->e)) {
		tree->left = insert_bst(tree->left, data);
	} else if (less(tree->e, data)) {
		tree->right = insert_bst(tree->right, data);
	}

	tree->size = size_bst(tree->left) + size_bst(tree->right) + 1;

	return tree;
}

int height_bst(BST* tree) {
  if (tree == NULL) {
    return -1;
  }

  int e = height_bst(tree->left);
  int d = height_bst(tree->right);

  if (e < d) {
    return d + 1;
  }

  return e + 1;
}

void free_bst(BST* tree) {
  if (tree == NULL) return;
  free_bst(tree->left);
  free_bst(tree->right);

  free(tree);
}

