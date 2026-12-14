#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 50
// struktura osobe, uglavnom isto izgleda uvijek
typedef struct _Person {
    char name[MAX];
    char lastName[MAX];
    int birthYear;
    struct _Person* next;
} Person;

// Prototipovi funkcija
//Ovdje definiram prototipe za sve funkcije koje će se koristiti u programu (kao da ih najavim programu) 
int clearInput(void);
int readInt(int* value);
int readText(char* text);
int inputPerson(Person** newPerson);

int addToBeginning(Person** head, Person* newPerson);
int addToEnd(Person** head, Person* newPerson);
int printList(const Person* head);
int findPerson(Person* head, const char* lastName, Person** found);
int deletePerson(Person** head, const char* lastName);

int addAfter(Person* head, const char* lastName, Person* newPerson);
int addBefore(Person** head, const char* lastName, Person* newPerson);
int sortList(Person* head);

int writeToFile(const Person* head, const char* fileName);
int readFromFile(Person** head, const char* fileName);
int freeList(Person** head);

int main(void)          //ovdje tek main pocinje
{
    Person* head = NULL;
    Person* newPerson = NULL;
    Person* found = NULL;

    char lastName[MAX];
    char fileName[MAX];

	int choice = -1;            // inicijalizacija varijable choice na -1 kako bi se ušlo u while petlju (jer je jedan od slucajeva i 0)
    int status = 0;            

    while (choice != 0) {
        printf("\n========== IZBORNIK ==========\n");
        printf("1. Dodaj osobu na pocetak\n");
        printf("2. Dodaj osobu na kraj\n");
        printf("3. Ispisi listu\n");
        printf("4. Pronadi osobu po prezimenu\n");
        printf("5. Obrisi osobu po prezimenu\n");
        printf("6. Dodaj osobu iza odredene osobe\n");
        printf("7. Dodaj osobu ispred odredene osobe\n");
        printf("8. Sortiraj listu po prezimenima\n");
        printf("9. Upisi listu u datoteku\n");
        printf("10. Procitaj listu iz datoteke\n");
        printf("0. Izlaz\n");
        printf("Odabir: ");

		status = readInt(&choice);          // poziv funkcije readInt koja čita cijeli broj s ulaza i sprema ga u varijablu choice

        if (status != 0) {
            if (feof(stdin) || status < 0)
                break;

            printf("Neispravan unos. Unesite broj.\n");
            continue;
        }

        status = 0;

        switch (choice) {
        case 1: 
        case 2:
            status = inputPerson(&newPerson);

			if (status == 0) {                                                      // ako je unos osobe uspješan, dodaj je na početak (case 1) ili kraj liste (case 2)
                if (choice == 1)
                    status = addToBeginning(&head, newPerson);
                else
                    status = addToEnd(&head, newPerson);

                if (status == 0)
                    printf("Osoba je dodana.\n");
            }
            break;

        case 3:
            status = printList(head);
            break;

        case 4:
            printf("Prezime osobe koju trazite: ");
            status = readText(lastName);

            if (status == 0) {
                status = findPerson(head, lastName, &found);

                if (status == 0) {
                    printf("%s %s %d\n",
                        found->name,
                        found->lastName,
                        found->birthYear);
                }
            }
            break;

        case 5:
            printf("Prezime osobe koju zelite obrisati: ");
            status = readText(lastName);

            if (status == 0) {
                status = deletePerson(&head, lastName);

                if (status == 0)
                    printf("Osoba je obrisana.\n");
            }
            break;

        case 6:
        case 7:
            printf("Prezime osobe %s koje dodajete novu: ",
                choice == 6 ? "iza" : "ispred");

            status = readText(lastName);

            if (status == 0)
                status = findPerson(head, lastName, &found);

            if (status == 0)
                status = inputPerson(&newPerson);

            if (status == 0) {
                if (choice == 6)
                    status = addAfter(head, lastName, newPerson);
                else
                    status = addBefore(&head, lastName, newPerson);

                if (status == 0)
                    printf("Osoba je dodana.\n");
                else
                    free(newPerson);
            }
            break;

        case 8:
            status = sortList(head);

            if (status == 0)
                printf("Lista je sortirana.\n");
            break;

		case 9:     // Upis liste u datoteku
            printf("Naziv datoteke, npr. osobe.txt: ");
			status = readText(fileName);                    // poziv funkcije readText koja čita naziv datoteke s ulaza i sprema ga u varijablu fileName

			if (status == 0) {                              // ako je unos naziva datoteke uspješan, poziva se funkcija writeToFile koja upisuje listu u datoteku
                status = writeToFile(head, fileName);

                if (status == 0)
                    printf("Lista je upisana u datoteku.\n");
            }
            break;

        case 10:
            printf("Naziv datoteke, npr. osobe.txt: ");
            status = readText(fileName);                    

			if (status == 0) {                            // ako je unos naziva datoteke uspješan, poziva se funkcija readFromFile koja čita listu iz datoteke i dodaje je na kraj liste
                status = readFromFile(&head, fileName);               

                if (status == 0)
                    printf("Podaci su dodani na kraj liste.\n");
            }
            break;

        case 0:
            printf("Kraj programa.\n");
            break;

        default:
			status = 1;                              // neispravan unos, nepostojeca opcija
            break;
        }

        if (status > 0)
            printf("Korisnicka greska: neispravan unos, "
                "nepostojeca opcija ili osoba nije pronadena.\n");
        else if (status < 0)
            printf("Sistemska greska: problem s memorijom "
                "ili ulazom/izlazom.\n");
    }

	freeList(&head);          // oslobadja memoriju zauzetu za listu prije izlaska iz programa

	return 0;           // kraj programa
}

// Funkcije ovdje počinju

// Uklanja ostatak trenutnog retka iz ulaza
int clearInput(void)
{
    int character = getchar();

    while (character != '\n' && character != EOF)
        character = getchar();

	if (ferror(stdin))     // provjerava je li došlo do pogreške prilikom čitanja s ulaza
        return -1;

    return 0;
}

// Cita jedan cijeli broj bez dodatnih znakova u retku
int readInt(int* value)
{
    int result;
    int character;
    int invalid = 0;

    result = scanf("%d", value);

    if (result != 1) {
        if (clearInput() < 0)
            return -1;

        return 1;
    }

    character = getchar();

	while (character != '\n' && character != EOF) {   // provjerava je li nakon unosa broja uneseno nešto drugo osim razmaka, tabulatora ili povratka na početak retka
        if (character != ' ' && character != '\t' &&
            character != '\r')
            invalid = 1;

        character = getchar();
    }

    if (ferror(stdin))
        return -1;

    if (invalid)
        return 1;

    return 0;
}

// Cita jednu rijec, najvise MAX - 1 znakova
int readText(char* text)
{
    int result;
    int character;
    int invalid = 0;

	result = scanf("%49s", text);               // čita riječ s ulaza i sprema je u varijablu text, ograničavajući unos na 49 znakova jer /0 zauzima jedno mjesto u nizu

    if (result != 1) {
		if (clearInput() < 0)                   // ako unos nije uspješan, poziva se funkcija clearInput koja uklanja ostatak trenutnog retka iz ulaza
            return -1;

        return 1;
    }

    character = getchar();

    while (character != '\n' && character != EOF) {
        if (character != ' ' && character != '\t' &&
            character != '\r')
            invalid = 1;

        character = getchar();
    }

    if (ferror(stdin))
        return -1;

    if (invalid)
        return 1;

    return 0;
}

// Stvara osobu i predaje njezinu adresu kroz argument
int inputPerson(Person** newPerson)
{
    Person* person = NULL;
    int status;

    *newPerson = NULL;

    person = malloc(sizeof(Person));

    if (person == NULL)
        return -1;

    person->next = NULL;

    printf("Ime: ");
    status = readText(person->name);

    if (status == 0) {
        printf("Prezime: ");
        status = readText(person->lastName);
    }

    if (status == 0) {
        printf("Godina rodenja: ");
        status = readInt(&person->birthYear);
    }

    if (status != 0) {
        free(person);
        return status;
    }

    *newPerson = person;

    return 0;
}

int addToBeginning(Person** head, Person* newPerson)
{
    newPerson->next = *head;
    *head = newPerson;

    return 0;
}

int addToEnd(Person** head, Person* newPerson)
{
    Person* current = *head;

    if (*head == NULL) {
        *head = newPerson;
        return 0;
    }

    while (current->next != NULL)
        current = current->next;

    current->next = newPerson;

    return 0;
}

int printList(const Person* head)
{
    const Person* current = head;

    if (current == NULL) {
        if (printf("Lista je prazna.\n") < 0)
            return -1;

        return 0;
    }

    while (current != NULL) {
        if (printf("%s %s %d\n",
            current->name,
            current->lastName,
            current->birthYear) < 0)
            return -1;

        current = current->next;
    }

    return 0;
}

int findPerson(Person* head, const char* lastName, Person** found)
{
    Person* current = head;

    *found = NULL;

    while (current != NULL) {
        if (strcmp(current->lastName, lastName) == 0) {
            *found = current;
            return 0;
        }

        current = current->next;
    }

    return 1;
}

int deletePerson(Person** head, const char* lastName)
{
    Person* current = *head;
    Person* previous = NULL;

    while (current != NULL &&
        strcmp(current->lastName, lastName) != 0) {

        previous = current;
        current = current->next;
    }

    if (current == NULL)
        return 1;

    if (previous == NULL)
        *head = current->next;
    else
        previous->next = current->next;

    free(current);

    return 0;
}

// A. Dodavanje iza odredene osobe
int addAfter(Person* head, const char* lastName, Person* newPerson)
{
    Person* target = NULL;
    int status = findPerson(head, lastName, &target);

    if (status != 0)
        return status;

    newPerson->next = target->next;
    target->next = newPerson;

    return 0;
}

// B. Dodavanje ispred odredene osobe
int addBefore(Person** head, const char* lastName, Person* newPerson)
{
    Person* current = *head;
    Person* previous = NULL;

    while (current != NULL &&
        strcmp(current->lastName, lastName) != 0) {

        previous = current;
        current = current->next;
    }

    if (current == NULL)
        return 1;

    newPerson->next = current;

    if (previous == NULL)
        *head = newPerson;
    else
        previous->next = newPerson;

    return 0;
}

// C. Sortiranje po prezimenima
int sortList(Person* head)
{
    Person* current = NULL;
    char tempName[MAX];
    char tempLastName[MAX];
    int tempYear;
    int swapped = 1;

    if (head == NULL)
        return 0;

	while (swapped) {    // dok god se vrsi zamjena elemenata, lista nije sortirana
        swapped = 0;
        current = head;

        while (current->next != NULL) {
            if (strcmp(current->lastName,
                current->next->lastName) > 0) {

                strcpy(tempName, current->name);
                strcpy(tempLastName, current->lastName);
                tempYear = current->birthYear;

                strcpy(current->name, current->next->name);
                strcpy(current->lastName,
                    current->next->lastName);
                current->birthYear = current->next->birthYear;

                strcpy(current->next->name, tempName);
                strcpy(current->next->lastName, tempLastName);
                current->next->birthYear = tempYear;

                swapped = 1;
            }

            current = current->next;
        }
    }

    return 0;
}

// D. Upis liste u datoteku
int writeToFile(const Person* head, const char* fileName)
{
    FILE* file = fopen(fileName, "w");
    const Person* current = head;

    if (file == NULL)
        return -1;

    while (current != NULL) {
        if (fprintf(file, "%s %s %d\n",
            current->name,
            current->lastName,
            current->birthYear) < 0) {

            fclose(file);
            return -1;
        }

        current = current->next;
    }

    if (fclose(file) != 0)
        return -1;

    return 0;
}

// E. Citanje iz datoteke
int readFromFile(Person** head, const char* fileName)
{
    FILE* file = fopen(fileName, "r");
	// proces ucitavanja iz datoteke se odvija u privremenoj listi, a tek nakon uspjesnog ucitavanja se spaja s glavnom listom
    Person* loadedHead = NULL;      
    Person* loadedTail = NULL;
    Person* newPerson = NULL;

    char name[MAX];
    char lastName[MAX];
    int birthYear;
    int result;

    if (file == NULL)
        return -1;

    result = fscanf(file, "%49s %49s %d",
        name, lastName, &birthYear);

    while (result == 3) {
        newPerson = malloc(sizeof(Person));

        if (newPerson == NULL) {
            freeList(&loadedHead);
            fclose(file);
            return -1;
        }

        strcpy(newPerson->name, name);
        strcpy(newPerson->lastName, lastName);
        newPerson->birthYear = birthYear;
        newPerson->next = NULL;

        if (loadedHead == NULL)
            loadedHead = newPerson;
        else
            loadedTail->next = newPerson;

        loadedTail = newPerson;

        result = fscanf(file, "%49s %49s %d",
            name, lastName, &birthYear);
    }

    if (ferror(file)) {
        freeList(&loadedHead);
        fclose(file);
        return -1;
    }

    // Pogresan ili nepotpun zapis u datoteci
    if (result != EOF) {
        freeList(&loadedHead);

        if (fclose(file) != 0)
            return -1;

        return 1;
    }

    if (fclose(file) != 0) {
        freeList(&loadedHead);
        return -1;
    }

    // Spajanje tek nakon uspjesnog ucitavanja
    if (loadedHead != NULL)
        return addToEnd(head, loadedHead);

    return 0;
}

int freeList(Person** head)
{
    Person* temp = NULL;

    while (*head != NULL) {
        temp = *head;
        *head = (*head)->next;
        free(temp);
    }

    return 0;
}