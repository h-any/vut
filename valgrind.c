/**
 * Kostra programu pro praci s polem.
 * 2020, Ales Smrcka
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct
{
    unsigned year;
    char *name;
} Person;

typedef struct
{
    unsigned len;
    Person *data;
} PersonArray;

// Konstruktor. Nastavi data o osobe z parametru
void person_ctor(Person *p, unsigned year, const char *name)
{
    p->year = year;
    p->name = (char*)malloc(strlen(name) + 1);
    strcpy(p->name, name);
}

// Destruktor. Vycisti zaznam o osobe
void person_dtor(Person *p)
{
    if (!p) return;
    free(p->name);
    p->name = NULL;
    p->year = 0;
    // chyba! neni uvolnovana pamet pro jmeno
}

// Presune data osoby src na dst
void person_move(Person *src, Person *dst) 
{
    *dst = *src;    
}

// Zkopiruje data o osobe ze src na dst
// Vraci NULL, pokud se nepovedlo
void *person_copy(Person *src, Person *dst)
{
    *dst = *src;
    
    dst->name = (char*)malloc(sizeof(char)*(strlen(src->name)+1));
    strcpy(dst->name, src->name);

    return dst;
    // chyba! Neni provadena kopie jmena
}

// Zameni data dvou zaznamu
void person_swap(Person *a, Person *b)
{
    Person tmp = *a;
    *a = *b;
    *b = tmp;
}

// Porovna dve osoby. Vraci <0, >0, 0, pokud a<b, a>b, a=b.
int person_cmp(Person *a, Person *b)
{
    if (a->year < b->year) {
        return -1;
    }
    if (a->year > b->year) {
        return +1;
    }
    return strcmp(a->name, b->name);
}

// Konstruktor pole.
void array_ctor(PersonArray *a)
{
    a->len = 0;
    a->data = NULL;
}

//
void array_dtor(PersonArray *a)
{
    if (!a) {
        return;
    }

   for (int i = 0; i < a->len; i++){
    free(a->data[i].name);   
   } 
   
   free(a->data);
   a->data = NULL;

    // chyba! Je potreba zlikvidovat postupne vsechny zaznamy.
}

// Zvetsi velikost pole o 1 (increment).
// Vraci NULL, pokud se nepovedlo.
void *array_inc(PersonArray *a)
{
    void *p = realloc(a->data, (a->len + 1) * sizeof(Person));
    if (p == NULL) {
        return NULL;
    }
    a->len++;
    return a->data = (Person*)p;
}

// Vlozi zaznam o osobe na posledni pozici v poli, ktere bude rozsireno.
// Zaznam o osobe je zkopirovan.
void *array_append(PersonArray *a, Person *p)
{
    if (array_inc(a)) {
        return person_copy(p, &a->data[a->len - 1]);
    } else {
        return NULL;
    }
}

// Odstrani z pole prvek na indexu idx.
void array_remove(PersonArray *a, unsigned int idx)
{
    if (idx>=a->len) return;
    free(a->data[idx].name);
    
    for (unsigned i = idx ; i < a->len-1; i++) {
        a->data[i] = a->data[i+1];
    }
    if (a->len) {
        a->data = realloc(a->data, a->len * sizeof(Person));
    }
}

// Najde v poli osobu, ktera ma nejmensi year (a pripadne prvni v abecede)
// Minimum hleda od indexu idx. Pro hledani v celem poli treba zadat index 0.
// Vyuzijte funkci person_cmp
unsigned int array_find_min(PersonArray *a, int idx)
{
    int min = idx;
    for (size_t i = idx; i < (a->len - 1); i++){
        int cmp = person_cmp(&a->data[i], &a->data[i+1]);
        if (cmp < 0) {
            min = i+1;
        }
    }
    return min;
}

//Seradi osoby v poli podle jejich roku (a pripadne jmena)

void array_sort(PersonArray *a)
{
    if (!a || a->len < 2) return;

    for (size_t i = 0; i < a->len - 1; i++) {
        size_t min = i;
        for (size_t j = i + 1; j < a->len; j++) {
            if (person_cmp(&a->data[j], &a->data[min]) < 0) {
                min = j;
            }
        }
        if (min != i) {
            Person tmp = a->data[i];
            a->data[i] = a->data[min];
            a->data[min] = tmp;
        }
    }
}

void array_print(PersonArray *a)
{
    for (unsigned i = 0; i < a->len; i++) {
        if (i) {
            printf(", ");
        }
        printf("[%d, %s]", a->data[i].year, a->data[i].name);
    }
    putchar('\n');
}

int main()
{
    PersonArray a;
    array_ctor(&a);

    // Vytvorime nekolik osob
    Person p1;
    person_ctor(&p1, 2000, "Bill");
    Person p2;
    person_ctor(&p2, 2010, "Amanda");
    Person p3;
    person_ctor(&p3, 1990, "Joe");

    // Osoby postupne NAKOPIRUJEME do pole (na konec, append)
    array_append(&a, &p1);
    array_append(&a, &p2);
    array_append(&a, &p3);
    // jeste vytvorime ctvrtou osobu, oproti 1. se bude lisit rokem.
    p1.year = 1990;
    array_append(&a, &p1);

    array_print(&a);


    // Odstranime docasne vytvorene zaznamy o osobach
    // Vsechny osoby by mely mit zaznam v poli
    person_dtor(&p1);
    person_dtor(&p2);
    person_dtor(&p3);

    // [2000, Bill], [2010, Amanda], [1990, Joe], [1990, Bill]
    array_print(&a);

    // Najdeme prvni prvek
    unsigned int idx = array_find_min(&a, 0);
    printf("Minimalni prvek v poli je na indexu: %u\n", idx);

    // Seradime
    array_sort(&a);

    // [1990, Bill], [1990, Joe], [2000, Bill], [2010, Amanda]
    array_print(&a);

    array_dtor(&a);
    return 0;
}