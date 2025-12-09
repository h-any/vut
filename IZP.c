#include <stdio.h>
#include <string.h>
#include <stdlib.h>

int find_max(int cisla[]){

    int max = 0;
    for (int i = 0; i < 10; ++i){
        if (max < cisla[i]){
            max = cisla[i];
            }
    }
    printf("%d\n", max);
    return 0;
}

int main (int argc, char*argv[]){

    if (argc>1){
        int cisla_list[10];

        for (int i = 0; i < 10; i++)
            cisla_list[i] = atoi(argv[1]);
        

        find_max(cisla_list);

    }else {
        printf("ERROR\n");
    }

    return 0;
}
