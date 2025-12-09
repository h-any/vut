
#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#include <ctype.h>

bool lengthExceeded(char first[], char second[]) {
    if (strlen(first) > strlen(second)) {
        return true;
    }
    else {
        return false;
    }
}

bool equals(char first[], char second[]) {
    // printf("Comparing %s with %s\n", first, second);
    if (strcasecmp(first, second) == 0) {
        return true;
        // printf("COMPARED!!!!!\n");
    }

    else {
        return false;
    }
}

bool containChar(char first, char second[]) {
    for (int i = 0; i < strlen(second); i++) {
        if (second[i] == first) {
            return true;
        }
    }
    return false;
}

bool containString(char first[], char second[]) {
    if (lengthExceeded(first, second)) {
        return false;
    }
    
    if (equals(first, second)) {
        return true;
    }

    int lenFirst = strlen(first); 
    int lenSecond = strlen(second);

    for (int i = 0; i < lenSecond; i++) {
        char temp[lenFirst + 1];

        for (int j = 0; j < lenFirst; j++) {
            temp[j] = second[j + i];
        }
        temp[lenFirst] = '\0';

        if (equals(temp, first)) {
            return true;
        }
    }
    return false;
}

void placeInto(char value, char output[], int *count) {
    if (value == '\0') {
        return;
    }
    output[(*count)++] = value;
    output[*count] = '\0';
}

void handleLine(char* filterKey, char line[], char output[], char potentialResult[], int* foundCount) {
    if (filterKey == NULL) {
        if (!containChar(line[0], output)) {
            placeInto(line[0], output, foundCount);
            strcpy(potentialResult, line);
        }
    }
    else {
        if (containString(filterKey, line) && tolower(filterKey[0] == tolower(line[0]))) {
            char next = line[strlen(filterKey)];
            if (!containChar(next, output)) {
                placeInto(next, output, foundCount);
                strcpy(potentialResult, line);
            }
        }
    }
}

int main(int argc, char *argv[]) {
    
    char line[50];
    char output[100] = "";
    char potentialResult[50];
    int foundCount = 0;
    bool special = false;

    while (scanf("%49s", line) != EOF) {
        if (argc > 1) {
            handleLine(argv[1], line, output, potentialResult, &foundCount);
        }
        else {
            handleLine(NULL, line, output, potentialResult, &foundCount);
        }
        if (equals(argv[1], line)) {
            printf("FOUND: %s\n", line);
            special = true;
        }
    }
    if (foundCount == 1 && !special) {
        printf("FOUND: %s\n", potentialResult);
    }
    else {
        printf("ENABLE: %s\n", output);
    }

    return 0;
}