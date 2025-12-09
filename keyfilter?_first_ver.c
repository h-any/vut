/*
Keyfilter
Autor: Hana Vymazalová
*/

#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#include <ctype.h>

bool already_in_ZP(char pismeno, char list[]){
    for (int i = 0; i < strlen(list); i++){
        if (list[i] == pismeno){
            return true;
        }
    }
    return false;
}

bool you_guessed_it(char input_pismenoB[], char linesB[]){
    if (strcasecmp(input_pismenoB, linesB) == 0){
        return true;
    }
    return false;
}

bool input_in_line(char input_pismenoC[], char linesC[]){
    if (strlen(input_pismenoC) > strlen(linesC)){
        return false;
    }

    char vytazok[strlen(input_pismenoC) + 1]; //+1 aby sme pridali \0 na ukoncenie stringu

    for (int i = 0; i < strlen(linesC); i++){
        strncpy(vytazok, linesC + i, strlen(input_pismenoC));
        //printf(" %s ", vytazok);
        if (you_guessed_it(vytazok, input_pismenoC)){
            return true;
        }
    }
    return false;
}

void odstranenie_duplikatov(char final_wo_dupe[]){
    bool dupe = false;
    int index = 0;

    for (int i = 0; i < strlen(final_wo_dupe); i++ ){
        for (int j = 1; j < strlen(final_wo_dupe); j++ ){
            if (final_wo_dupe[i] == final_wo_dupe[j]){
                dupe = true;
                break;

        } else {
            dupe = false;
        }

        if (!dupe){
            final_wo_dupe[++index] = final_wo_dupe[i];
        }
        }
            
         
    }
    final_wo_dupe[index] = '\0';
}



int main(int argc, char *argv[]) {    
    char final_ZP[46] = ""; //46 aby bolo pre kazde pismeno v abecede volne miesto, ZP = zaciatocne pismeno
    char lines[50];
    int pocet = 0;
    char odlozene_lines[50];

    while (fgets (lines, sizeof(lines), stdin) != NULL){
        printf("%s\n", lines);
        

        if (argc == 1){
            if (!already_in_ZP(lines[0],final_ZP)){
                final_ZP[pocet++] = lines[0];
            }
        }
        if (argc == 2){
            char input_pismeno[30];
            strcpy(input_pismeno, argv[1]);

            if (you_guessed_it(input_pismeno,lines)){
                printf("Found: %s", lines);
                return 0;
            }

            int dlzka_IP = strlen(input_pismeno);
            
            if (input_in_line(input_pismeno, lines) && (tolower(input_pismeno[0]) == tolower(lines[0]))) { //hladam na zaciatku line nie v strede / na konci
                
                char next = lines[strlen(input_pismeno)];
                final_ZP[pocet] = next;
                final_ZP[pocet + 1] = '\0';
                strcpy(odlozene_lines, lines);
                /*if (!already_in_ZP(next, final_ZP)){
                    final_ZP[pocet] = next;
                    final_ZP[pocet + 1] = '\0';
                    strcpy(odlozene_lines, lines);
                }*/
                pocet++;
            }
        }
    }

    if(pocet == 1){
        printf("Found: %s\n",odlozene_lines);
    } else if (pocet > 1) { 
        odstranenie_duplikatov(final_ZP);
        printf("Enable: %s\n",final_ZP);
    }
    else {
        printf("Not found\n");
    }

 
   return 0;
}