#define _CRT_SECURE_NO_WARNINGS	
#include <stdio.h>
#include <stdlib.h>

typedef struct _TreeNode {
	int value;
	struct _TreeNode* left;
	struct _TreeNode* right;
} Tree;

// Prototipovi funkcija
Tree* createTree(int value);
Tree* insertTree(Tree* root, int value);
Tree* findTree(Tree* root, int value);
Tree* deleteTree(Tree* root, int value);
Tree* findMin(Tree* root);
int inorder(Tree* root);
int preorder(Tree* root);
int postorder(Tree* root);
int levelOrder(Tree* root);
int freeTree(Tree* root);


// Glavna funkcija
int main() {
	Tree* root = NULL;
	int choice = 0;
	int value;

	while (choice != 8) {
		printf("\n\n1. Dodavanje elementa");
		printf("\n2. Inorder ispis");
		printf("\n3. Preorder ispis");
		printf("\n4. Postorder ispis");
		printf("\n5. Level order ispis");
		printf("\n6. Trazenje elementa");
		printf("\n7. Brisanje elementa");
		printf("\n8. Izlaz");

		printf("\nOdabir: ");
		scanf("%d", &choice);

		if (choice == 1) {
			printf("Unesi vrijednost: ");
			scanf("%d", &value);
			root = insertTree(root, value);
		}
		else if (choice == 2) {
			inorder(root);
		}
		else if (choice == 3) {
			preorder(root);
		}
		else if (choice == 4) {
			postorder(root);
		}
		else if (choice == 5) {
			levelOrder(root);
		}
		else if (choice == 6) {
			printf("Unesi vrijednost koju trazis: ");
			scanf("%d", &value);

			if (findTree(root, value) != NULL) {
				printf("Element je pronaden!");
			}
			else {
				printf("Element nije pronaden!");
			}
		}
		else if (choice == 7) {
			printf("Unesi vrijednost koju zelis obrisati: ");
			scanf("%d", &value);
			root = deleteTree(root, value);
		}
		else if (choice != 8) {
			printf("Neispravan odabir!");
		}
	}

	freeTree(root);

	return 0;
}




// FUNKCIJE
// Funkcija za kreiranje novog čvora stabla
Tree* createTree(int value) {

	Tree* newTree = (Tree*)malloc(sizeof(Tree));

	newTree->value = value;
	newTree->left = NULL;
	newTree->right = NULL;

	return newTree;
}

// Funkcija za umetanje novog čvora u stablo
Tree* insertTree(Tree* root, int value) {
	if (root == NULL) {
		return createTree(value);
	}

	if (value < root->value) {
		root->left = insertTree(root->left, value);
	} else if (value > root->value) {
		root->right = insertTree(root->right, value);
	}

	return root;
}

// Funkcija za pronalaženje čvora u stablu
Tree* findTree(Tree* root, int value) {
	if (root == NULL || root->value == value) {
		return root;
	}
	if (value < root->value) {
		return findTree(root->left, value);
	} else {
		return findTree(root->right, value);
	}
}

// Funkcija za pronalaženje minimalnog čvora u stablu
Tree* findMin(Tree* root) {

	while (root->left != NULL) {
		root = root->left;
	}

	return root;
}


// Funkcija za inorder redoslijed prolaska kroz stablo
// lijevo dijete -> roditelj -> desno dijete
int inorder(Tree* root) {

	if (root != NULL) {
		inorder(root->left);
		printf("%d ", root->value);
		inorder(root->right);
	}

	return 0;
}

// Funkcija za preorder redoslijed prolaska kroz stablo
// roditelj -> lijevo dijete -> desno dijete
int preorder(Tree* root) {
	if (root != NULL) {
		printf("%d ", root->value);
		preorder(root->left);
		preorder(root->right);
	}
	return 0;
}

// Funkcija za postorder redoslijed prolaska kroz stablo
// lijevo dijete -> desno dijete -> roditelj
int postorder(Tree* root) {
	if (root != NULL) {
		postorder(root->left);
		postorder(root->right);
		printf("%d ", root->value);
	}
	return 0;
}

// Funkcija za level order redoslijed prolaska kroz stablo
// roditelj -> lijevo dijete -> desno dijete ("kat po kat" od najviše do najniže)
int levelOrder(Tree* root) {

	if (root == NULL) {
		return 0;
	}

	Tree** queue = (Tree**)malloc(100 * sizeof(Tree*));

	int front = 0;
	int rear = 0;

	queue[rear++] = root;

	while (front < rear) {

		Tree* temp = queue[front++];

		printf("%d ", temp->value);

		if (temp->left != NULL) {
			queue[rear++] = temp->left;
		}

		if (temp->right != NULL) {
			queue[rear++] = temp->right;
		}
	}

	free(queue);

	return 0;
}

// Funkcija za brisanje čvora iz stabla
Tree* deleteTree(Tree* root, int value) {
	if (root == NULL) {
		return root;
	}
	if (value < root->value) {
		root->left = deleteTree(root->left, value);
	} else if (value > root->value) {
		root->right = deleteTree(root->right, value);
	} else {
		if (root->left == NULL) {
			Tree* temp = root->right;
			free(root);
			return temp;
		} else if (root->right == NULL) {
			Tree* temp = root->left;
			free(root);
			return temp;
		}

		Tree* temp = findMin(root->right);
		root->value = temp->value;
		root->right = deleteTree(root->right, temp->value);
	}
	return root;
}

// Funkcija za oslobađanje memorije stabla
int freeTree(Tree* root) {
	if (root != NULL) {
		freeTree(root->left);
		freeTree(root->right);
		free(root);
	}
	return 0;
}