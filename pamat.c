#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>

typedef struct dynamic_array {
    int *values;
    size_t size;
    size_t capacity;
} DynamicArray;

DynamicArray *dyn_array_ctor() {
    DynamicArray *dyn_array = malloc (sizeof(DynamicArray));
    if (!dyn_array){
        return NULL;
    }

    dyn_array -> values = calloc(2,sizeof(dyn_array));
    if (!dyn_array->values){
        free (dyn_array);
        return NULL;
    }

    dyn_array ->capacity = 2;
    dyn_array ->size = 0;
    
    return dyn_array;
}

bool dyn_array_try_reserve(DynamicArray *dyn_array, size_t size){
    int *r = realloc(dyn_array->values, size);
        if (!r){
            return false;
        }
    return true;
}

void dyn_array_add (DynamicArray *dyn_array, int value) {
    if (dyn_array->size == dyn_array->capacity){
        dyn_array->capacity += 4;
        int *r = realloc(dyn_array->values, dyn_array->capacity *sizeof(int));
        if (!r) {
            printf ("ERROR");
        };

        dyn_array->values = r;
    }

    dyn_array->values[dyn_array->size] = value; 
    dyn_array->size += 1;
}

void dyn_array_drop (DynamicArray *dyn_array){
    dyn_array->values[dyn_array->size] = 0;
    dyn_array->size -= 1;
}

void dyn_array_dtor(DynamicArray *dyn_array){
    free (dyn_array ->values);
    free (dyn_array);
    dyn_array = NULL;
}


int main (int argc, char *argv[]) {
    if (argc != 2) {
        fprintf (stderr, "ERROR: num of arg should be 2\n");
        return EXIT_FAILURE;
    }

    DynamicArray *dyn_array = dyn_array_ctor();
    if (dyn_array == NULL){
        fprintf(stderr, "ERROR: could not allocate\n");
        return EXIT_FAILURE;
    }
    int x = 1;
    for (int i = 0; i < 10; i++){
        dyn_array_add (dyn_array, x);
        x+=1;   
        printf("%d %d", dyn_array->capacity, dyn_array->size);
    }

    return EXIT_SUCCESS;
}
//if size = capacity, zvacsit capacity, do valuse calloc polia, 