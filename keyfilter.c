/*
IZP First project - Keyfilter
Author: Hana Vymazalova
Date: 17.10.2025
Note: program works as expected
*/

#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINES 42
#define MAX_LINE_LEN 100


//function declarations
int filter (char text[MAX_LINES][MAX_LINE_LEN], int lines_num, char letter[]);
int trim_first_letter(char text[][MAX_LINE_LEN], int lines_num, char letters []);
void extract_first_letters(char text[MAX_LINES][MAX_LINE_LEN], int lines_num, char first_letters[], char letter[]);
void deduplicate(char deduplicated[]);
void print_found (char text[MAX_LINES][MAX_LINE_LEN]);
void print_next (char text[MAX_LINES][MAX_LINE_LEN]);
void to_upper(char text[]);
void replace_space(char text[]);
void sort_alphabet(char text[], char sorted[]);



int filter (char text[MAX_LINES][MAX_LINE_LEN], int lines_num, char letter[]){
    //filters addresses based on the specified prefix
    //only entries beginning with "letter" are retained

    char filtered_text[MAX_LINES][MAX_LINE_LEN];
    int match_count = 0; //tracks the number of matching adresses

    for (int i = 0; i < lines_num; i++){
        bool match = true; 

        for (int j = 0; letter[j] != '\0'; j++){
            if (text[i][j] != letter[j]){
                match = false;
                break;
            }
        }

        if (match){
            strncpy (filtered_text[match_count],text[i], MAX_LINE_LEN);
            match_count++;
        }
    }

    //overwrites original text array with filtered results
    for (int i = 0; i < match_count; i++){
        strncpy (text[i],filtered_text[i], MAX_LINE_LEN);
    }

    return match_count;
}

int trim_first_letter(char text[MAX_LINES][MAX_LINE_LEN], int lines_num, char letters []){
    //prepares text for processing the characters following the prefix

    char trimmed_text[MAX_LINES][MAX_LINE_LEN];
    int trim_len = strlen(letters);

    for (int i = 0; i < lines_num; i++){
        strncpy(trimmed_text[i], text[i] + trim_len, MAX_LINE_LEN);
    }

    return 0;
}

void extract_first_letters(char text[MAX_LINES][MAX_LINE_LEN], int lines_num, char first_letters[], char letter[]){
    //extracts the first character following the prefix in each line

    int index = 0;
    int len = strlen(letter);

    for (int i = 0; i < lines_num; i++){
        if (text[i][len] != '\0' && text[i][len] != '\n'){
            first_letters[index++] = text[i][len];
        }
    }

    first_letters[index] = '\0';
}

void deduplicate(char deduplicated[]){
    //removes duplicates

    bool dupe = false;
    int index = 0;

    for (int i = 0; i < strlen (deduplicated)+1; i++ ){
        dupe = false;

        for (int j = 0; j < i; j++ ){
            if (deduplicated[i] == deduplicated[j]){
                dupe = true;
                break;
            }
        }

        if (!dupe){
            deduplicated[index++] = deduplicated[i];
        }
    }

    deduplicated[index] = '\0';
}

void print_found (char text[MAX_LINES][MAX_LINE_LEN]) {
    printf("Found:%s\n", text[0]);
}

void to_upper(char text[]){
    //converts all characters in the string to uppercase

    for (int i = 0;  text[i] != '\0'; i++){
        text[i] = toupper(text[i]);
    }
}

void sort_alphabet(char text[], char sorted[]){
    //sorts characters in alphabetical order 

    int len = strlen(text);
    strcpy(sorted,text);

    for (int i = 0; i < len ; i++){
        for (int j = i + 1; j < len; j++){
            if (sorted[i] > sorted[j]){
                char temp = sorted[i]; //temporarily store character to swap
                sorted[i] = sorted[j];
                sorted[j] = temp;
            }
        }
    }
}

int main (int argc, char *argv[]){
    char text[MAX_LINES][MAX_LINE_LEN];
    char first_letters[100];
    char sorted [100];
    int lines_num = 0;
    
    //read input lines and convert to uppercase
    while (lines_num < MAX_LINES && fgets (text[lines_num], sizeof(text[lines_num]), stdin) != NULL){
        to_upper(text[lines_num]);
        lines_num++;
    }
    
    if (argc == 2){
        //process with a user-specified prefix

        char letter[100];
        strncpy(letter, argv[1], sizeof(letter));
        letter[sizeof(letter)-1] = '\0';
        to_upper(letter);

        int match_count = filter(text, lines_num,letter);
        
            if (match_count == 1){
                print_found(text);
                return 0;
            }
            if (match_count == 0){
                printf("Not found\n");
                return 0;
            }
    
        trim_first_letter(text, match_count, letter);
        extract_first_letters(text, match_count, first_letters, letter);

        if (match_count > strlen(first_letters)){
            //special case: multiple addresses match the prefix
            printf("Found: %s\n", letter);
        }

        deduplicate(first_letters);
        sort_alphabet(first_letters, sorted);
        printf("Enable: %s\n", sorted);
    
    }
    else if (argc == 1){
        //no prefix provided, processes all input lines

        extract_first_letters(text, lines_num, first_letters, "");
        deduplicate(first_letters);
        sort_alphabet(first_letters, sorted);
        printf("Enable: %s\n", sorted);
    }
    else{
        //invalid number of arguments
        printf("Segmentation error\n");
    }

  return 0;
}