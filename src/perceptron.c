#include "perceptron.h"
#include <stdlib.h>
#include <math.h>

Perceptron *perceptron_create(int dim, double lr) {
    if (dim <= 0 || lr <= 0.0) {
        return NULL;
    }

    Perceptron *p = malloc(sizeof(Perceptron));
    if (p == NULL) {
        return NULL;
    }

    p->weights = malloc((size_t)dim * sizeof(double));
    if (p->weights == NULL) {
        free(p);
        return NULL;
    }

    for (int i = 0 ; i < dim ; i++) {
        p->weights[i] = 0.0;
    }

    p->biais = 0.0;
    p->dim = dim;
    p->lr = lr;

    return p;
}

void perceptron_free(Perceptron *p) {
    if (p == NULL) {
        return;
    }

    free(p->weights);
    free(p);
}

double sigmoide (double z)
{
    return 1/(1+exp(-z));
}

double perceptron_prediction(const Perceptron *p,const double *x)
{
    double z=0.0;
    for (int i=0; i<p->dim; i++)
    {
        z=z+(p->weights[i]*x[i]);
    }            
    z=z+p->biais;
    return sigmoide (z);

}

void perceptron_uppdate (Perceptron *p,double *x, int label)
{
    if (p == NULL || x == NULL)
    {
        return;
    }
    double y=perceptron_prediction( p, x);
    double erreur = label - y;
    for (int i=0; i<p->dim; i++)
    {
        p->weights[i]= p->weights[i] + (p->lr * erreur * x[i]);
    }
    p->biais = p->biais + (p->lr * erreur);

}

void perceptron_entrainer (Perceptron *p, Dataset *d, int epoques)
{
    if (p == NULL || d == NULL || epoques <=0)
    {
        return;
    }
    for (int e=0; e<epoques; e++)
    {
        dataset_melanger(d);
        for (int i=0; i< d->n; i++)
        {
            perceptron_uppdate(p, d->X[i], d->labels[i]);
        }
    }
}

double accuracy(const Perceptron *p, Dataset *d){
    int compteur_correct =0;
    int classe =0;
    for(int i=0; i < d->n; i++){
        double y= perceptron_prediction(p,d->X[i]);
        if (y>=0.5){
        classe=1;
    }
    else classe=0; 
    if (classe == d->labels[i]){
      compteur_correct=compteur_correct+1;  
    }
}
return (double)compteur_correct/d->n;

}
