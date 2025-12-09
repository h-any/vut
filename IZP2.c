#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>

//STRUKTURY
//array je homogenny, strcuct je heterogenny
//typedef aby sme nemuseli pisat struck zakazdym

typedef struct date {
    unsigned int year;
    unsigned int month;
    unsigned int day;
} Date;

typedef struct time{
    unsigned int hour;
    unsigned int minute;
    unsigned int second;
} Time;

typedef struct measurement {
    struct date Date;
    struct time Time;
    float temperature;
} Measurement;

void date_print (const Date date){
    printf("%02u.%02u.%02u", date.day, date.month, date.year);
}
void time_print (const Time time){
    printf("%02u:%02u:%02u", time.hour, time.minute, time.second);
}
void measurement_print (const Measurement measurement){
    printf("%02u %02u %02u", date_print, time_print, temperature);
}

Measurement measurement_looad (void){
    Measurement new;
    //format of the measurement: DD.MM.YYYY <SPACE> HH:MM:SS <SPACE><TEMPRERATURE>

    scanf(
        "%u.%u.%u.%u.%u.%u.%f",
        &new. date.day,
        &new. date.month,
        &new. date.year,
        &new. time.hour,
        &new. time.minute,
        &new. time.second,
        &new.temperature,
    )
    return new;
}

int main (void){

    Date today = {
        .year = 2025,
        .month = 10,
        .day = 16,
    };

    date_print(today);

    return 0;
}