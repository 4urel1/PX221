#ifndef DATASET_H
#define DATASET_H

typedef struct {
    int n;         
    int dim;       
    double **X;   
    int *labels;   
} Dataset;

Dataset *dataset_create(int n, int dim);
void dataset_free(Dataset *d);

#endif
