/**
 * Kostra pro cviceni operaci nad jednosmerne vazanym seznamem.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

typedef struct {
    int id;
    char *name;
} Object;
 
typedef struct item Item;
struct item {
    Object data;
    Item *next;
};
 

typedef struct {
    Item *first;
} List;


/**
 * Inicializace seznamu. Vytvori prazdny seznam.
 */
List list_ctor() {
    // List *l = malloc(sizeof (List));

    // if (!*l) return NULL;
    // l->first = NULL;
    List l;
    l.first = NULL;

    return l;
}
 
/**
 * Inicializace polozky seznamu. Z objektu vytvori polozku bez naslednika.
 */
Item *item_ctor(Object data) {
    Item *n = malloc(sizeof(Item));
    if(!n) return NULL;

    n->data = data;
    n->next = NULL;

    return n;
}

/**
 * Vlozi polozku na zacatek seznamu.
 */
void list_insert_first(List *list, Item *i) {
    //create item, pointer in item to old first, old pointer to first to pointer to item
    if(!list || !i) return;

    i->next = list->first;
    list->first = i;
}
 
/**
 * Vrati true, pokud je seznam prazdny.
 */
bool list_empty(List *list) {

    if(!list || list->first == NULL) {
        return true;
    } else {
        return false;
    }
}
 
/**
 * Odstrani prvni prvek seznamu, pokud je.
 */
void list_delete_first(List *list) {
    if (list_empty(list)) return;

    Item *p = list->first; 
    list->first = p->next;

    free(p);
}
 
/**
 * Vrati pocet polozek seznamu.
 */
unsigned list_count(List *list) {

    Item *p = list->first;
    int count = 0;

    while (p){
        count++;
        p = p->next;
    }

    return count;
}
 
 
/**
 * Najde polozku seznamu s nejmensim identifikatorem. Vraci NULL, pokud je
 * seznam prazdny.
 */
Item *list_find_minid(List *list) {
    if (!list || list_empty(list)) return NULL;

    Item *p = list->first;
    Item *min_item = list->first;

    while (p){
        if (p->data.id < min_item->data.id){
            min_item = p;
        }
        p = p->next;
    }
    return min_item;
}
 
/**
 * Najde polozku seznamu s odpovidajicim jmenem objektu. Vraci NULL, pokud
 * takova polozka v seznamu neni.
 */
Item *list_find_name(List *list, char *name) {
    //pouzi strcmp
    if (!list || !name) return NULL;

    Item *p = list->first;
    
    while (p){
        if (strcmp (p->data.name, name) == 0){
            return p;
        }
        p = p->next;
    }
    return NULL;
}
 
/**
 * Uvolneni seznamu.
 */
void list_dtor(List *list) {
    if (!list) return;

    Item *p = list->first;

    while (p){
        Item *next = p->next;
        free(p);
        p = p->next;

    }
    list->first = NULL;

}

 
int main()
{
    printf("list_ctor...\n");
    List list = list_ctor();
 
    printf("list_empty...\n");
    printf("Seznam prazdny: %s\n", list_empty(&list) ? "ano" : "ne");
 
    Item *item;
 
    Object o1 = {42, "Honza"};
    printf("item_ctor...\n");
    item = item_ctor(o1);
    printf("list_insert_first...\n");
    list_insert_first(&list, item);
 
    printf("Seznam prazdny: %s\n", list_empty(&list) ? "ano" : "ne");
    printf("list_count...\n");
    printf("Pocet prvku v seznamu: %d\n", list_count(&list));
 
    Object o2 = {2, "Malem"};
    item = item_ctor(o2);
    printf("list_insert_first...\n");
    list_insert_first(&list, item);
 
    Object o3 = {0, "Kralem"};
    item = item_ctor(o3);
    printf("list_insert_first...\n");
    list_insert_first(&list, item);
 
    printf("Pocet prvku v seznamu: %d\n", list_count(&list));
 
    printf("Odstraneni prvniho prvku ze seznamu \n");
    list_delete_first(&list);
    printf("Pocet prvku v seznamu: %d\n", list_count(&list));
 
 
    // opetovne vlozeni objektu o1		
    item = item_ctor(o1);
    printf("list_insert_first...\n");
    list_insert_first(&list, item);
 
    printf("list_find_minid...\n");
    item = list_find_minid(&list);
    if (item != NULL) {
        printf("Polozka s nejmensim identifikatorem: {%d, \"%s\"}\n",
            item->data.id, item->data.name);
	}
	else
        printf("Polozka s nejmensim identifikatorem nenalezena\n");
 
    printf("list_find_name...\n");
    char* name = "Honza";
    item = list_find_name(&list, name);
    if (item != NULL) {
        printf("Polozka s daty %s nalezena\n", name);
	} 
	else
        printf("Polozka s daty %s nenalezena.\n",name);
 
    printf("list_dtor...\n");
    list_dtor(&list);
    printf("Seznam prazdny: %s\n", list_empty(&list) ? "ano" : "ne");
 
    return 0;
}