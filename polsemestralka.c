#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

int task1 (int argc, char* argv[]){
    for (int i = 0; i < argc ; i++){
        if (argv[i][0] == '-'){
            printf("%s\n", argv[i]+1);
        }
    }
    return 0;
}

int task2 (int argc, char* argv[]){
    int max = 0;
    
    if (argc == 4){
        for (int i = 0; i < argc; i++){
            int val = atoi(argv[i]);
            if (val > max){
                max = val;
            }
        }
        printf("MAX: %d\n", max);
    } else{
        printf("SEG ERROR");
    }

    return 0;
}

int task3 (int argc, char* argv[]){
    int pocet = 0;

    for (int arg = 1; arg < argc; arg++){
        int dlzka = strlen(argv[arg]) -1;

        if (argv[arg][0] == argv[arg][dlzka]){
            pocet++;
        }
    }
    printf("%d\n", pocet);
    return 0;
}

void swap (double* a, double* b){
    double c = *a;
    *a = *b;
    *b = c;
}

void transponuj_matici(double** matice, int delka){
    for (int sloupec; sloupec < delka; sloupec++ ){
        for (int radek; radek < delka; radek++){
            swap( &matice[sloupec][radek], &matice[radek][sloupec]);
        }
    }
}

int task4 (int argc, char* argv[]){
    int pocet = 0;

    for (int i = 1; i < argc - 1; i++){
        if (atoi(argv[i]) > 0){
            printf("%s\n", argv[i]);
            pocet++;
        }
    }
    printf("%d\n", pocet);
    return 0;
}

typedef struct{
    int vek;
    float vyska;
    char meno[25];
} Osoba;

void vytvor_osoby(Osoba osoby[], int n) {

    for (int i = 0; i < n; i++){
        int nah_vek = rand() % 30 + 1;
        int nah_vyska = rand() % 200 + 150;

        osoby[i].vek = nah_vek;
        osoby[i].vyska = nah_vyska;
    }
}

int task5 (void){
    int pocet = 4;
    int illegal = 0;

    Osoba osoby[pocet];
    vytvor_osoby(osoby, pocet);

    for (int i = 0; i < pocet; i++) {
        printf("%d, vyska %.1f cm\n", osoby[i].vek, osoby[i].vyska);
    }
    
    for (int i = 0; i < pocet; i++){
        if (osoby[i].vek < 18){
            illegal++;
        }
    }
    printf("%d\n", illegal);
    return 0;
}

void priemer(int pole[], int n){
    int sucet = 0;
    
    for (int i = 0; i<n; i++){
        sucet += pole[i];
    }
    int priemer = sucet / n;
    printf("%d\n", priemer);
}

int main (int argc, char* argv[]){
    if (argc < 2) {
        printf("Zadaj cisla ako argumenty.\n");
        return 1;
    }

    
    int pocet = argc - 1;
    int pole[pocet];

    for (int i = 0; i < argc; i++){
        pole[i] = atoi(argv[i+1]);

    }
    priemer (pole, pocet);

    return 0;
}

