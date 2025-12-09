#include <stdio.h>
#include <stdlib.h>
// dobrat izp, zorientovat sa, zacat riesit iel, kuknut ius

struct vector{
    int *values;
    unsigned int size;

};

struct vector *vector_ctor (unsigned int size){
    struct vector *p_new = (struct vector *)malloc(sizeof(struct vector));
    if (p_new == NULL){
        return NULL;
    }

    p_new -> values = (int *)malloc(sizeof(int)* size);
    if (p_new == NULL){
        free(p_new);
        return NULL;
    }
    for (int i = 0; i < size; ++i){
        p_new -> values [i] = 0;
    }
    p_new -> size = size;
    return p_new;
}

void vector_init (struct vector *p_vec, int *values){
    if (p_vec == NULL){
         return NULL;
    }
    for (int i = 0; i < sizeof(p_vec); i++){
        p_vec -> values[i] = values[i];
    }

}

void vector_dtor (struct vector *p_vec){
    free (p_vec);

}
void vector_add (struct vector *p_lhs, struct vector *p_rhs, struct vector *p_out){
    if (sizeof(p_lhs) != sizeof(p_rhs)){
        printf("seg error");
    }
    int *values;

    for (int i = 0; i < sizeof(p_lhs); ++i){
        p_out -> values[i] = p_lhs -> values[i] + p_rhs -> values [i];
    }
}

void vector_mul_scalar (struct vector *p_vec, int scalar, struct vector *p_out){
    
    int *values;

    for (int i = 0; i < sizeof(p_vec); ++i){
        p_out -> values[i] = values[i] *scalar;
    }

}

int main (void){
    struct vector *p_vec = vector_ctor(3);
    int values [3] = {1, 2, 3};
    
    vector_init (p_vec, values);
    printf("(%d, %d, %d)\n", p_vec -> values[0], p_vec -> values[1], p_vec -> values[2]);

    vector_add (p_vec, p_vec, p_vec);
    printf("(%d, %d, %d)\n", p_vec -> values[0], p_vec -> values[1], p_vec -> values[2]);

    vector_mul_scalar (p_vec, 2, p_vec);
    printf("(%d, %d, %d)\n", p_vec -> values[0], p_vec -> values[1], p_vec -> values[2]);

    vector_dtor(p_vec);

    return 0;
}