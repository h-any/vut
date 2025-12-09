#include <stdio.h>
#include <stdlib.h>
#include <string.h>


int my_strlen (char str[]){
    int a = 0;
    for (int i = 0; str[i] != '\0'; i++){
        a++;
    }
    printf("%d\n", a);
    return a;
}

int main (int argc, char*argv[]){
    if (argc>1){
        my_strlen(argv[1]);

    }else {
        printf("ERROR\n");
}
return 0;
}
