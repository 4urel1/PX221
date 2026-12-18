#ifndef PERCEPTRON_H
#define PERCEPTRON_H
#include "dataset.h"

typedef struct {
    double *weights;
    double biais;    
    int dim;         
    double lr;      
} Perceptron;

Perceptron *perceptron_create(int dim, double lr);
void perceptron_free(Perceptron *p);

double sigmoide(double z);
double perceptron_prediction(const Perceptron *p,const double *x);
#ifndef PERCEPTRON_H
#define PERCEPTRON_H
#include "dataset.h"

typedef struct {
    double *weights;
    double biais;    
    int dim;         
    double lr;      
} Perceptron;

typedef struct {
    int TP; 
    int FP; 
    int TN;
    int FN; 
} MatriceConfusion;

MatriceConfusion calculer_matrice_confusion(Perceptron *p, Dataset *d, int classe_positive);
double matrice_accuracy(MatriceConfusion m);
double matrice_precision(MatriceConfusion m);
double matrice_rappel(MatriceConfusion m);
double matrice_f1_score(MatriceConfusion m);


Perceptron *perceptron_create(int dim, double lr);
void perceptron_free(Perceptron *p);

double sigmoide(double z);
double perceptron_prediction(Perceptron *p, double *x);

void perceptron_uppdate (Perceptron *p, double *x, int label);
void perceptron_entrainer (Perceptron *p, Dataset *d, int epoques);
double perceptron_accuracy (Perceptron *p, Dataset *d);

#endif
void perceptron_uppdate (Perceptron *p, double *x, int label);
void perceptron_entrainer (Perceptron *p, Dataset *d, int epoques);

double accuracy(const Perceptron *p, Dataset *d);

#endif
