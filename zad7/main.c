#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>


// STRUKTURA DIREKTORIJA
typedef struct _Directory {
    char name[50];
    struct _Directory* firstChild;
    struct _Directory* nextSibling;
    struct _Directory* parent;
} Directory;


// PROTOTIPOVI FUNKCIJA
Directory* createDirectory(char* name, Directory* parent);
Directory* makeDirectory(Directory* current);
Directory* changeDirectory(Directory* current);
Directory* goBack(Directory* current);
int printDirectory(Directory* current);
Directory* freeDirectory(Directory* root);


// GLAVNA FUNKCIJA
int main() {

    int choice = 0;

    Directory* root = createDirectory("C:", NULL);

    if (root == NULL) {
        return 1;
    }

    Directory* current = root;

    while (choice != 5) {

        printf("\n\n===== DOS IZBORNIK =====\n");
        printf("Trenutni direktorij: %s\n", current->name);
        printf("1 - md (novi direktorij)\n");
        printf("2 - cd dir (ulazak u direktorij)\n");
        printf("3 - cd.. (povratak)\n");
        printf("4 - dir (ispis direktorija)\n");
        printf("5 - Izlaz\n");
        printf("Odaberite opciju: ");

        if (scanf("%d", &choice) != 1) {
            printf("Neispravan unos!\n");

            while (getchar() != '\n');
            choice = 0;
            continue;
        }

        switch (choice) {

        case 1:
            current = makeDirectory(current);
            break;

        case 2:
            current = changeDirectory(current);
            break;

        case 3:
            current = goBack(current);
            break;

        case 4:
            printDirectory(current);
            break;

        case 5:
            printf("Izlaz iz programa...\n");
            break;

        default:
            printf("Neispravna opcija!\n");
        }
    }

    freeDirectory(root);

    return 0;
}


// FUNKCIJE ZA RAD S DIREKTORIJIMA
// STVARANJE NOVOG DIREKTORIJA
Directory* createDirectory(char* name, Directory* parent) {

    Directory* newDirectory = (Directory*)malloc(sizeof(Directory));

    if (newDirectory == NULL) {
        printf("Greska pri alokaciji memorije!\n");
        return NULL;
    }

    strcpy(newDirectory->name, name);

    newDirectory->firstChild = NULL;
    newDirectory->nextSibling = NULL;
    newDirectory->parent = parent;

    return newDirectory;
}


// DODAVANJE NOVOG DIREKTORIJA (md)
Directory* makeDirectory(Directory* current) {

    char name[50];

    printf("Unesite ime novog direktorija: ");
    scanf("%49s", name);

    Directory* newDirectory = createDirectory(name, current);

    if (newDirectory == NULL) {
        return current;
    }

    if (current->firstChild == NULL) {
        current->firstChild = newDirectory;
    }
    else {
        Directory* temp = current->firstChild;

        while (temp->nextSibling != NULL) {
            temp = temp->nextSibling;
        }

        temp->nextSibling = newDirectory;
    }

    printf("Direktorij uspjesno kreiran!\n");

    return current;
}


// ULAZAK U PODDIREKTORIJ (cd dir)
Directory* changeDirectory(Directory* current) {

    char name[50];

    printf("Unesite ime direktorija: ");
    scanf("%49s", name);

    Directory* temp = current->firstChild;

    while (temp != NULL) {

        if (strcmp(temp->name, name) == 0) {
            printf("Ulazite u direktorij: %s\n", name);
            return temp;
        }

        temp = temp->nextSibling;
    }

    printf("Direktorij ne postoji!\n");

    return current;
}


// POVRATAK U PRETHODNI DIREKTORIJ (cd..)
Directory* goBack(Directory* current) {

    if (current->parent == NULL) {
        printf("Vec se nalazite u pocetnom direktoriju!\n");
        return current;
    }

    return current->parent;
}


// ISPIS SADRZAJA DIREKTORIJA (dir)
int printDirectory(Directory* current) {

    Directory* temp = current->firstChild;

    printf("\nSadrzaj direktorija %s:\n", current->name);

    if (temp == NULL) {
        printf("Direktorij je prazan.\n");
        return 0;
    }

    while (temp != NULL) {
        printf("%s\n", temp->name);
        temp = temp->nextSibling;
    }

    return 1;
}


// OSLOBADANJE MEMORIJE
Directory* freeDirectory(Directory* root) {

    if (root == NULL) {
        return NULL;
    }

    Directory* temp = root->firstChild;

    while (temp != NULL) {
        Directory* next = temp->nextSibling;
        freeDirectory(temp);
        temp = next;
    }

    free(root);

    return NULL;
}
