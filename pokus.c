#include <stdio.h>

void foo(char arr[]);
void bar(char *parr);

int main(){
    char text[10] = "Hello!";
    foo(text);
    printf("\nmain1: %s",text);
    bar(text);
    printf("\nmain2: %s",text);
    return 0;
}

void foo(char arr[]){
    printf("\nfoo1: %s",arr);
    arr = "world";
    printf("\nfoo2: %s",arr);
}

void bar(char *parr){
    printf("\nbar1: %s",parr);
    parr = "world";
    printf("\nbar2: %s",parr);
}