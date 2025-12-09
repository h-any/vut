#include <stdio.h>
#include <math.h>

#define ERROR_RETURN_CODE -1
#define ARRAY_SIZE 5

int task1(){
    int first=5;
    float second=1.23456;
    float third=1.23456;
    double fourth=2.12345;

    printf("%d\n",first);
    printf("%.3f\n",second);
    printf("%f\n",third);
    printf("%f\n",fourth);

    return 0;
}

int task2(){
    printf("%f\n",pow(2,3));
    return 0;
}

char b;
char my_to_lower(char b){
    if (!(b > 'A' && b < 'Z')) {
        return ERROR_RETURN_CODE;
    }
    return b + 32;
}

int task3(){
    if (b>96){
        printf("the letter %d is lowercase\n", b);
    } else {
        printf("the letter %d is uppercase....'%c' ----> '%c'\n",b,b,my_to_lower(b));
    }

    return 0;
}

int task4(){
    for (int i=0; i<10; ++i){
        printf("%d", i);
    }

    printf("\n");

    int i=0;
    while (i<10){
        printf("%d",i);
        i++;
    }

    printf("\n");
    return 0;
}

int task5(){
    int arr[] = {2,4,5,1,6};
    int max = arr[0];

    for (int i=0; i < ARRAY_SIZE; ++i) {
        if (max < arr[i]){
            max = arr[i];
        }
        printf("%d\n",arr[i]);
    }

    printf("%d\n", max);
    return 0;
}

int main(){
    int final = 0;
    int arr[] = {5,6,9,2,1};

    for (int i=0; i < ARRAY_SIZE; ++i){
        if (arr[i] %2 != 0){
            final += arr[i]*(-1);
        }

        printf("%d\n",final);
        return 0;
    }
}
