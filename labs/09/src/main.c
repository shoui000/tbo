#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "bst.h"

int generate_tree(int num) {
  BST *tree = init_bst();

  for (int i = 0; i < num; i++) {
    int r = rand();

    tree = insert_random_bst(tree, i);
  }

  int h = height_bst(tree);

	printf("Tamanho da árvore: %d   ||   ", size_bst(tree));
	printf("Altura da árvore antes do balanceamento: %d\n", h);

	// tree = balance_bst(tree);
	//  h = height_bst(tree);
	// printf("   ||   Altura da árvore depois do balanceamento: %d\n", h);

  free_bst(tree);

  return h;
}

void test_generate_tree(int tree_size) {
  int h = 0;
  double sum = 0;

  for (int i = 0; i < 10; i++) {
    h = generate_tree(tree_size);

    sum += h;
  }

  printf("Média das alturas: %lf\n", sum / 10.0);
}

int main(int argc, char **argv) {
  srand(time(NULL));

  int tree_size = atoi(argv[1]);

  test_generate_tree(tree_size);

  return 0;
}
