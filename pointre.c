#include <stdio.h>
#include <string.h>

// PREROB == FOTKY

void find_understring (char *arr1, char *arr2, int size1, int size2){
    char found[50];
    int a = 0;
    
    for (int i = 0; i < size1; i++){
        if (arr1[i] == arr2[a]){
            //nasli sme prve pismeno z druheho stringu
            if (size2 == 1){
                printf ("found: %c", arr2[0]);
            }
            if (i+1 = NULL){
                printf("OUT OF STRING");
                break;
            }
            a+=1;
            if (arr1[i+1] == arr2[a]){
                printf("found: %s", arr2);
            }
        } 
    

    }
}

int main(int argc, char **argv){
    if (argc == 2){
        char arr1[50];
        strncpy (arr1, argv[1], 50);
        printf("%s\n", arr1);

        char arr2[50];
        strncpy (arr2, argv[2], 50);

        find_understring(arr1, arr2, strlen(arr1), strlen(arr2));

    } else {
        printf("SEG ERROR");
    }
}