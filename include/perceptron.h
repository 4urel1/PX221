#ifndef PERCEPTRON_H
#define PERCEPTRON_H

typedef struct {
    double *weights;
    double bias;    
    int dim;         
    double lr;      
} Perceptron;

Perceptron *perceptron_create(int dim, double lr);
void perceptron_free(Perceptron *p);

#endif