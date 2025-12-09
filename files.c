#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>


Measurement measurement_looad (void){
    Measurement new;
    //format of the measurement: DD.MM.YYYY <SPACE> HH:MM:SS <SPACE><TEMPRERATURE>

    fscanf(
        "%u.%u.%u.%u.%u.%u.%f",
        
    )
    return new;
}

int main(int argc, char *argv[]){
    FILE *p_file = fopen(argv[1], "r");
    if (p_file == NULL){
        return EXIT_FAILURE;
    }

    fscanf (p_file, char buffer_line);
    while (fgets(buffer_line, 1023, p_file) != NULL) {
        printf("%s", buffer_line);
    }
    printf("\n");

    fclose(p_file);
    return EXIT_SUCCESS;
}