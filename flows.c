/*
IZP Second project - Flows
Author: Hana Vymazalova
Date: 6.12.2025
Note: program works as expected
*/


#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

//define structures
typedef struct {
    int id;
    double b;
    double t;
    double d;
    double s;
} Flow;

typedef struct {
    int size; 
    int *flows;
} Cluster;

typedef struct {
    double min_dest;
    int index1;
    int index2;
} Result;

//main arrays + their counts
int line_count = 0; 
char **l = NULL;

int flow_count = 0;
Flow **f = NULL;

int cluster_count = 0;
Cluster **c = NULL;

//functions declarations
int main (int argc, char* argv[]);
void file_loader (char file_name[]);
void flow_loader();
void cluster_loader ();
void merge_clusters (int c_idx1, int c_idx2);
void sort_flows_in_clusters();
void sort_flow_ids (Cluster *c);
void sort_clusters();
void print_clusters();
int cluster_finder(Flow *f);
bool in_same_cluster(Flow *f1, Flow *f2);
double solve_s (unsigned packet_count, double total_bytes);
double solve_distance(Flow *f1, Flow *f2, double Wb, double Wt, double Wd, double Ws);
Result shortest_distance (double Wb, double Wt, double Wd, double Ws);


int main (int argc, char* argv[]){
    if (argc<2){
        printf("Error: missing input file. \n");
       return EXIT_FAILURE;
    }
    
    file_loader(argv[1]);
    flow_loader();
    cluster_loader();
    
    //run main algorithm only if all parameters are specified
    if (argc == 7){
        int N = atoi(argv[2]);
        double Wb = atof(argv[3]);
        double Wt = atof(argv[4]);
        double Wd = atof(argv[5]);
        double Ws = atof(argv[6]);
        while (cluster_count > N){
            Result res = shortest_distance(Wb, Wt, Wd, Ws);
            merge_clusters(cluster_finder(f[res.index1]), cluster_finder(f[res.index2]));
        }
    } else{
        printf("Incorrect parameters for alghoritm - each flow considered its own cluster.\n");
    }

    sort_flows_in_clusters();
    sort_clusters();
    print_clusters();

    //frees memory
    for (int i = 0; i < line_count; i++){
        free(l[i]);
    }
    for (int i = 0; i < flow_count; i++){
        free(f[i]);
    }
    for (int i = 0; i < cluster_count; i++){
        free(c[i]->flows);
        free(c[i]);
    }

    free(l);
    free(f);
    free(c);

    return 0;
}

//loads information from input file to line array
void file_loader (char file_name[]){
    FILE *file = fopen(file_name, "r");
    if (!file) {
        printf("Error: cannot open file.\n");
        exit(EXIT_FAILURE);
    }

    int capacity = 0;
    char buffer[1024];

    while (fgets (buffer, sizeof(buffer), file)){
        if (line_count == capacity){
            capacity += 8;
            l = realloc(l, capacity * sizeof(char*));
            if (!l){
                printf("Error: realloc failed.\n");
                exit(EXIT_FAILURE);
            }
        }
    
        l[line_count] = malloc(strlen(buffer) + 1);
        strcpy (l[line_count], buffer);
        line_count++;
    }

    if (line_count < 2){
        printf("Error: no flows in input file.\n");
        exit(EXIT_FAILURE);
        }

    fclose(file);
}

//extracts flow structure from line array into flow array
void flow_loader(){
    int count_from_file = 0;
    if (sscanf(l[0], "count=%d", &count_from_file) != 1){
        printf("Error: invalid format of the first line.\n");
        exit(EXIT_FAILURE);
    }
    
    flow_count = line_count - 1;
    if (count_from_file != flow_count){
        printf("Error: count doesnt match number of flows.\n");
        exit(EXIT_FAILURE);
    }

    //allocates memory for each flow in the array
    f = malloc(flow_count * sizeof(Flow*));
    if (!f){
        perror ("Error: malloc fail.\n");
        exit(EXIT_FAILURE);
    }

    for (int i = 0; i < flow_count; i++){
        f[i] = malloc(sizeof(Flow));
        if (!f[i]){
            printf("Error: malloc fail.\n");
            exit(EXIT_FAILURE);
        }
    }
    
    //loads data to flows
    for (int i = 0; i < flow_count; i++){ 
        int id;
        double b,t,d;
        unsigned packet_count;
        
        //+1 to skip first line with count
        if (sscanf(l[i+1], "%d %*s %*s %lf %lf %u %lf", &id, &b, &t, &packet_count, &d) != 5){
            printf("Error: wrongly assigned line %d : %s\n", i, l[i]);
            exit(EXIT_FAILURE);
        }
            
        f[i]->id = id;
        f[i]->b = b;
        f[i]->t = t;
        f[i]->d = d;
        f[i]->s = solve_s(packet_count ,b);
    }
}

//creates initial cluster array where each flow is one cluster
void cluster_loader (){
    cluster_count = line_count - 1;

    c = malloc (cluster_count * sizeof(Cluster*));
    if (!c){
        printf("Error: malloc error.\n");
        exit(EXIT_FAILURE);
    }
    for (int i = 0; i < cluster_count; i++){
        c[i] = malloc(sizeof(Cluster));
        c[i]->size = 1; //only 1 flow at the start
        c[i]->flows = malloc(sizeof(int));
        if (!c[i]->flows){
            printf("Error: malloc error.\n");
            exit(EXIT_FAILURE);
        }
        c[i]->flows[0] = f[i]->id;
    }
}

//merges two clusters and creates a new cluster array that replaces the original one
//this function doesn't put clusters in order, neither their flows - everything will be sorted at the end
void merge_clusters (int c_idx1, int c_idx2){
    //allocate new array with 1 less item than original array
    Cluster **merged_c = malloc ((cluster_count - 1) * sizeof(Cluster*));
    if (!merged_c){
        printf("Error: malloc error.\n");
        exit(EXIT_FAILURE);
    }
    
    //copies all clusters that are not marked for merge and stay as is
    int merged_idx = 0;
    for (int i = 0; i < cluster_count; i++){
        if (i == c_idx1 || i == c_idx2){
            continue;
        }
        merged_c[merged_idx++] = c[i];
    }

    //create new cluster in the last item - merged_idx is pointing to the last item
    merged_c[merged_idx] = malloc (sizeof(Cluster));
    merged_c[merged_idx]->size = c[c_idx1]->size + c[c_idx2]->size;
    merged_c[merged_idx]->flows = malloc(merged_c[merged_idx]->size * sizeof(int));
    if (!merged_c[merged_idx]->flows){
        printf("Error: malloc error.\n");
        exit(EXIT_FAILURE);
    }

    //copy flow ids from two original clusters into the new one
    int f_idx = 0;
    for (int i = 0; i < c[c_idx1]->size; i++){
        merged_c[merged_idx]->flows[f_idx++] = c[c_idx1]->flows[i];
    }
    for (int i = 0; i < c[c_idx2]->size; i++){
        merged_c[merged_idx]->flows[f_idx++] = c[c_idx2]->flows[i];
    }
    
    free(c[c_idx1]->flows);
    free(c[c_idx1]);
    free(c[c_idx2]->flows);
    free(c[c_idx2]);

    cluster_count--;
    free(c);
    c = merged_c;
    
}

//sorts flow ids in all clusters
void sort_flows_in_clusters(){
    for (int i = 0; i < cluster_count; i++){
        sort_flow_ids(c[i]);
    }
}

//sorts flow ids inside provided cluster 
void sort_flow_ids (Cluster *c){
    bool swapped = false;

    for (int i = 1; i < c->size; i++){
        if (c->flows[i]<c->flows[i-1]){
            swapped = true;
            int temp = c->flows[i];
            c->flows[i] = c->flows[i-1];
            c->flows[i-1] = temp;
        }
    }

    if (swapped) sort_flow_ids(c);
}

//sorts all clusters based on their first flow id
void sort_clusters(){
    bool swapped = false;
    
    for (int i = 1; i < cluster_count; i++){
        if (c[i]->flows[0] < c[i-1]->flows[0]){
            swapped = true;
            Cluster *temp = c[i];
            c[i] = c[i-1];
            c[i-1] = temp;
        }
    }
    if (swapped) sort_clusters();
}

void print_clusters(){
    printf("Clusters:\n");
    for (int i = 0; i < cluster_count; i++){
        printf("Cluster %d : ",i);
        for (int j = 0; j < c[i]->size; j++ ){
            printf("%d ", c[i]->flows[j]);
        }
        printf("\n");
    }

}

//returns cluster index of cluster which contains provided flow
int cluster_finder(Flow *f){
    for (int i = 0; i < cluster_count; i++){
        for (int j = 0; j < c[i]->size; j++){
            if (f->id == c[i]->flows[j]){
                return i;
            }
        }
    }
    printf("Error: flow doesnt belong to any cluster.\n");
    exit(EXIT_FAILURE);
}

bool in_same_cluster(Flow *f1, Flow *f2){
    return cluster_finder(f1) == cluster_finder(f2);
}

double solve_s (unsigned packet_count, double total_bytes){
    if (packet_count == 0){
        printf("Packet count is lower than zero, cant calculate average packet size.\n");
        exit(EXIT_FAILURE);
    }

    return total_bytes / packet_count;
}

//solves distance using Euklids distance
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

//finds shortest distance between two flows which are not part of the same cluster
//and returns this distance along with index of both flows
Result shortest_distance (double Wb, double Wt, double Wd, double Ws){
    double min_dist = 1e18; //infinity
    int index1 = 0;
    int index2 = 0;
    
    for (int i = 0; i < flow_count; i++){
        for (int j = i + 1; j < flow_count - 1; j++){
            if (in_same_cluster(f[i], f[j])){
                continue;
            }
            double dist = solve_distance(f[i],f[j], Wb, Wt, Wd, Ws);
            if (dist < min_dist) {
                min_dist = dist;
                index1 = i;
                index2 = j;
            }
        }
    }
    return (Result) {min_dist, index1, index2};
}