#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE 1024

#define EXIT_SUCCESS 0
#define FILE_ERROR_OPEN -1
#define MALLOC_ERROR -2
#define SCANF_ERROR -3

typedef struct _Polynomial {
    int coef;
    int exp;
    struct _Polynomial* next;
} Poly;

// Prototipi funkcija
int readPoly(Poly*, char*);
int insertSorted(Poly*, Poly*);
int addPoly(Poly*, Poly*, Poly*);
int multiplyPoly(Poly*, Poly*, Poly*);
int printPoly(Poly*);
int deletePoly(Poly*);

int main()
{
    FILE* fp = NULL;
    char buffer[MAX_LINE];

    int choice = 0;
    int status = EXIT_SUCCESS;

    Poly head1 = { 0, 0, NULL };
    Poly head2 = { 0, 0, NULL };
    Poly result = { 0, 0, NULL };

    fp = fopen("polynomials.txt", "r");

    if (fp == NULL)
    {
        printf("Greska pri otvaranju datoteke!\n");
        return FILE_ERROR_OPEN;
    }

    if (fgets(buffer, MAX_LINE, fp) == NULL)
    {
        printf("Greska pri citanju prvog polinoma!\n");
        fclose(fp);
        return SCANF_ERROR;
    }

    status = readPoly(&head1, buffer);

    if (status != EXIT_SUCCESS)
    {
        deletePoly(&head1);
        fclose(fp);
        return status;
    }

    if (fgets(buffer, MAX_LINE, fp) == NULL)
    {
        printf("Greska pri citanju drugog polinoma!\n");
        deletePoly(&head1);
        fclose(fp);
        return SCANF_ERROR;
    }

    status = readPoly(&head2, buffer);

    if (status != EXIT_SUCCESS)
    {
        deletePoly(&head1);
        deletePoly(&head2);
        fclose(fp);
        return status;
    }

    printf("\nIZBORNIK\n");
    printf("1 - Zbrajanje polinoma\n");
    printf("2 - Mnozenje polinoma\n");
    printf("Odabir: ");

    if (scanf("%d", &choice) != 1)
    {
        printf("Neispravan unos!\n");

        deletePoly(&head1);
        deletePoly(&head2);
        fclose(fp);

        return SCANF_ERROR;
    }

    switch (choice)
    {
    case 1:
        status = addPoly(&result, head1.next, head2.next);
        break;

    case 2:
        status = multiplyPoly(&result, head1.next, head2.next);
        break;

    default:
        printf("Neispravan odabir!\n");
        break;
    }

    if (status == EXIT_SUCCESS &&
        (choice == 1 || choice == 2))
    {
        printf("\nRezultat: ");
        printPoly(result.next);
    }
    else if (status != EXIT_SUCCESS)
    {
        printf("Doslo je do pogreske pri izracunu!\n");
    }

    deletePoly(&head1);
    deletePoly(&head2);
    deletePoly(&result);

    fclose(fp);

    return EXIT_SUCCESS;
}


int insertSorted(Poly* head, Poly* newPoly)
{
    Poly* current = head;
    Poly* temp = NULL;

    // Ako je koeficijent 0, nema potrebe za umetanjem
    if (newPoly->coef == 0) {
        free(newPoly);
        return EXIT_SUCCESS;
    }

    // Tražimo mjesto za novi element
    while (current->next != NULL && current->next->exp > newPoly->exp) {
        current = current->next;
    }

    // Ako postoji isti eksponent, zbrajamo koeficijente
    if (current->next != NULL &&
        current->next->exp == newPoly->exp) {

        current->next->coef += newPoly->coef;
        free(newPoly);

        // Ako je koeficijent postao 0, brišemo element
        if (current->next->coef == 0) {
            temp = current->next;
            current->next = temp->next;
            free(temp);
        }
    }
    else {
        // Umetanje novog elementa
        newPoly->next = current->next;
        current->next = newPoly;
    }

    return EXIT_SUCCESS;
}


int readPoly(Poly* head, char* str)
{
    int size = 0;
    Poly* newPoly = NULL;

    while (*str != '\0')
    {
        newPoly = (Poly*)malloc(sizeof(Poly));

        if (newPoly == NULL)
            return MALLOC_ERROR;

        size = 0;

        if (sscanf(str, " %dx^%d %n",
            &newPoly->coef, &newPoly->exp, &size) != 2)
        {
            free(newPoly);
            return SCANF_ERROR;
        }

        newPoly->next = NULL;

        insertSorted(head, newPoly);

        str += size;
    }

    return EXIT_SUCCESS;
}


int printPoly(Poly* current)
{
    if (current == NULL) {
        printf("0\n");
        return EXIT_SUCCESS;
    }

    if (current->coef > 0)
        printf("%d", current->coef);
    else
        printf("- %d", -current->coef);

    if (current->exp == 1)
        printf("x");
    else if (current->exp != 0)
        printf("x^%d", current->exp);

    current = current->next;

    while (current != NULL)
    {
        if (current->coef > 0)
            printf(" + ");
        else
            printf(" - ");

        if (current->coef < 0)
            printf("%d", -current->coef);
        else
            printf("%d", current->coef);

        if (current->exp == 1)
            printf("x");
        else if (current->exp != 0)
            printf("x^%d", current->exp);

        current = current->next;
    }

    printf("\n");

    return EXIT_SUCCESS;
}


int deletePoly(Poly* head)
{
    Poly* temp = NULL;

    while (head->next != NULL)
    {
        temp = head->next;
        head->next = temp->next;
        free(temp);
    }

    return EXIT_SUCCESS;
}


int addPoly(Poly* sum, Poly* poly1, Poly* poly2)
{
    Poly* temp = NULL;

    // Kopiranje prvog polinoma
    while (poly1 != NULL)
    {
        temp = (Poly*)malloc(sizeof(Poly));

        if (temp == NULL)
            return MALLOC_ERROR;

        temp->coef = poly1->coef;
        temp->exp = poly1->exp;

        insertSorted(sum, temp);

        poly1 = poly1->next;
    }

    // Kopiranje drugog polinoma
    while (poly2 != NULL)
    {
        temp = (Poly*)malloc(sizeof(Poly));

        if (temp == NULL)
            return MALLOC_ERROR;

        temp->coef = poly2->coef;
        temp->exp = poly2->exp;

        insertSorted(sum, temp);

        poly2 = poly2->next;
    }

    return EXIT_SUCCESS;
}

int multiplyPoly(Poly* product, Poly* poly1, Poly* poly2)
{
    Poly* temp = NULL;
    Poly* poly2first = poly2;

    while (poly1 != NULL)
    {
        poly2 = poly2first;

        while (poly2 != NULL)
        {
            temp = (Poly*)malloc(sizeof(Poly));

            if (temp == NULL)
                return MALLOC_ERROR;

            temp->coef = poly1->coef * poly2->coef;
            temp->exp = poly1->exp + poly2->exp;

            insertSorted(product, temp);

            poly2 = poly2->next;
        }

        poly1 = poly1->next;
    }

    return EXIT_SUCCESS;
}