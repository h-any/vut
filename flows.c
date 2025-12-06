/*
IZP Second project - Flows
Author: Hana Vymazalova
Date: 23.11.2025
Note: program is yet to be created
*/


//TODO dat main na zaciatok
//TODO pridat komentare


#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <ctype.h>
#include <math.h>


typedef struct {
    int id;
    double b;
    double t;
    double d;
    double s;
} Flow;

typedef struct {
    int *flows;
    int size;
} Cluster;

typedef struct {
    double min_dest;
    int index1;
    int index2;
} Result;

char **lines = NULL;
int capacity = 0;
int count = 0; 
Flow **f = NULL; //** lebo array

void file_loader (char file_name[]){
    FILE *file = fopen(file_name, "r");
    if (!file) {
        printf("Error: cannot open file");
        exit(EXIT_FAILURE);
    }

    char buffer[1024]; //temp miesto v pamati

    while (fgets (buffer, sizeof(buffer), file)){
        if (count == capacity){
            capacity += 8; //podmienka - ak zacinam(0) = priradim hodnotu 8, ak sa zaplni, zdvojnasobim
            lines = realloc(lines, capacity * sizeof(char*)); //char* lebo chcem vediet velkost riadku a na riadok sa dostanem pomocou ukazovatela
            if (!lines){
                printf("Error: realloc failed");
                exit(EXIT_FAILURE);
            }
        }
    
    lines[count] = malloc(strlen(buffer) + 1);
    strcpy (lines[count], buffer);
    count++;
}

if (count < 2){
    printf("Error: no flows\n");
    exit(EXIT_FAILURE);
    }

fclose(file);
}

double solve_s (unsigned packet_count, double total_bytes){
    if (packet_count == 0){
        printf("Packet count is lower than zero, cant calculate average packet size\n");
        exit(EXIT_FAILURE);
    }
    double s = total_bytes / packet_count;
    return s;
}

void flow_loader(){
    int count_from_file = 0;

    f = malloc((count - 1) * sizeof(Flow*));
    if (!f){
        perror ("Malloc fail");
        exit(EXIT_FAILURE);
    }
    for (int i = 0; i < count - 1; i++){
        f[i] = malloc(sizeof(Flow));
        if (!f[i]){
            printf("Error: malloc fail\n");
            exit(EXIT_FAILURE);
        }
    }

    if (sscanf(lines[0], "count=%d", &count_from_file) != 1){
        printf("Error: invalid format\n");
        exit(EXIT_FAILURE);
    }
    if (count_from_file != count -1){
        printf("Error: count doesnt match number of flows");
        exit(EXIT_FAILURE);
    }

    for (int i = 1; i < count; i++){ //i = 1 bc we are skipping count
        int id;
        double b,t,d;
        unsigned packet_count;

        if (sscanf(lines[i], "%d %*s %*s %lf %lf %u %lf", 
            &id, &b, &t, &packet_count, &d) != 5){
                printf("Error: wrongly assigned line %d : %s", i, lines[i]);
                exit(EXIT_FAILURE);
            }
        
        double s = solve_s(packet_count ,b);
        int idx = i - 1;

        f[idx]->id = id;
        f[idx]->b = b;
        f[idx]->t = t;
        f[idx]->d = d;
        f[idx]->s = s;

        //printf("%d %.lf %.lf %.2lf %.lf \n",f[idx]->id, f[idx]->b, f[idx]->t, f[idx]->d,  f[idx]->s);
    }
}

double solve_distance(Flow *f1, Flow *f2, double Wb, double Wt, double Wd, double Ws){
    if (Wb<0) Wb=0;
    if (Wt<0) Wt=0;
    if (Wd<0) Wd=0;
    if (Ws<0) Ws=0;

    if (!f1 || !f2) exit(EXIT_FAILURE);

    return sqrt (
        Wb * ((f1->b - f2->b) * (f1->b - f2->b)) +
        Wt * ((f1->t - f2->t) * (f1->t - f2->t)) +
        Wd * ((f1->d - f2->d) * (f1->d - f2->d)) +
        Ws * ((f1->s - f2->s) * (f1->s - f2->s))
    );
}

double cluster_distance(Cluster *c1, Cluster *c2, double Wb, double Wt, double Wd, double Ws){
    double min_dist = 1e18;
    for (int i = 0; i < c1->size; i++){
        int flow1 = c1->flows[i];
        for (int j = 0; j < c2->size; j++){
            int flow2 = c2->flows[j];
            double distance = solve_distance(f[flow1],f[flow2], Wb, Wt, Wd, Ws);
            if (distance < min_dist){
                min_dist = distance;
            }
        }
    return min_dist;
    }
}

Result shortest_distance (Cluster *clusters, int clusters_num, double Wb, double Wt, double Wd, double Ws){
    double min_dist = 1e18; //infinity
    int index1 = 0;
    int index2 = 0;
    
    for (int i = 0; i < clusters_num; i++){
        if (clusters[i].size == 0) continue;
        for (int j = i + 1; j < clusters_num; j++){
            if (clusters[i].size == 0) continue;

            double dist = cluster_distance(&clusters[i],&clusters[j], Wb, Wt, Wd, Ws);
            if (dist < min_dist) {
                min_dist = dist;
                index1 = i;
                index2 = j;
            }
        }
    }
    return (Result) {min_dist, index1, index2};
}
     
void merge_clusters (Clusters *c1, Clusters *c2){
    
}

void cluster_ctor (int N, double Wb, double Wt, double Wd, double Ws){
    if (N > count - 1 || N <= 0){
        printf("Error: logic error - wrongly assigned N\n");
        exit(EXIT_FAILURE);
    }
    printf("Clusters:\n");

    for (int i = 0; i < N; i++){
        Result res = shortest_distance(Wb, Wt, Wd, Ws);
        printf("cluster %d: %d %d\n", i, f[res.index1]->id, f[res.index2]->id);
        f[res.index1] = NULL;
        f[res.index2] = NULL;
    }
}

int main (int argc, char* argv[]){
    if (argc<2){
        printf("Missing input file. \n");
       return EXIT_FAILURE;
    }
    if (argc > 2 && argc < 7){
        printf("Error: isufficient args\n");
        return EXIT_FAILURE;
    }
    
    file_loader(argv[1]);
    flow_loader();
    
    if (argc == 2){
        //nie je N  - samostatne shluky
        printf("Clusters:\n");
        for (int i = 0; i < count - 1; i++){
            printf("cluster %d: %d\n", i, f[i]->id);
        }
    } else {
        int N = atoi(argv[2]);
        double Wb = atof(argv[3]);
        double Wt = atof(argv[4]);
        double Wd = atof(argv[5]);
        double Ws = atof(argv[6]);
        cluster_ctor(N, Wb, Wt, Wd, Ws);
    }

    for (int i = 0; i < count; i++){
        free(lines[i]);
    }
    for (int i = 0; i < count - 1; i++){
        free(f[i]);
    }

    free(lines);
    free(f);

    return 0;
}