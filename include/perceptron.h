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

void perceptron_uppdate (Perceptron *p, double *x, int label);
void perceptron_entrainer (Perceptron *p, Dataset *d, int epoques);

double accuracy(const Perceptron *p, Dataset *d);

#endif
