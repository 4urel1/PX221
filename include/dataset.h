#ifndef DATASET_H
#define DATASET_H

typedef struct {
    int n;         
    int dim;       
    double **X;   
    int *labels;   
} Dataset;

typedef struct{
    int dim;
    double *min;
    double *max;
} Normalisation;

Dataset *dataset_create(int n, int dim);
void dataset_free(Dataset *d);
Dataset *dataset_charger_csv(const char *chemin_fichier);
void dataset_melanger(Dataset *d);
int dataset_split(Dataset *d, double ratio, Dataset **train, Dataset **test);

Normalisation *calcul_parametres(Dataset *d);
void application_en_place(Dataset *d, Normalisation *n);
void liberation_parametres_normalisation(Normalisation *n);

#endif
