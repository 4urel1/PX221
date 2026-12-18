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

double perceptron_prediction( Perceptron *p, double *x)
{
    double z=0.0;
    for (int i=0; i<p->dim; i++)
    {
        z=z+(p->weights[i]*x[i]);
    }            
    z=z+p->biais;
    return sigmoide (z);

}

void perceptron_uppdate (Perceptron *p, double *x, int label)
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

double perceptron_accuracy (Perceptron *p, Dataset *d)
{
    if (p == NULL || d == NULL || d->n <= 0)
    {
        return 0.0;
    }

    int correct = 0;
    for (int i = 0; i < d->n; i++)
    {
        double pred = perceptron_prediction(p, d->X[i]);
        int classe;
        if (pred >= 0.5)
        {
            classe = 1;
        }
        else
        {
            classe = 0;
        }

        if (d->labels[i] == classe)
        {
            correct = correct + 1;
        }
    }

    double z = (double)correct / d->n;
    return z;
}


MatriceConfusion calculer_matrice_confusion(Perceptron *p, Dataset *d, int classe_positive)
{
    MatriceConfusion m = {0, 0, 0, 0};

    if (p == NULL || d == NULL)
    {
        return m;
    }

    for (int i = 0; i < d->n; i++)
    {
        double proba = perceptron_prediction(p, d->X[i]);
        int pred = (proba >= 0.5) ? 1 : 0;
        int reel = d->labels[i];

        int pred_positif = (pred == classe_positive);
        int reel_positif = (reel == classe_positive);

        if (reel_positif && pred_positif)
        {
            m.TP++;
        }
        else if (reel_positif && !pred_positif)
        {
            m.FN++;
        }
        else if (!reel_positif && pred_positif)
        {
            m.FP++;
        }
        else
        {
            m.TN++;
        }
    }

    return m;
}


double matrice_accuracy(MatriceConfusion m)
{
    int total = m.TP + m.FP + m.TN + m.FN;
    if (total == 0)
    {
        return 0.0;
    }
    return (double)(m.TP + m.TN) / total;
}

double matrice_precision(MatriceConfusion m)
{
    int denom = m.TP + m.FP;
    if (denom == 0)
    {
        return 0.0;
    }
    return (double)m.TP / denom;
}

double matrice_rappel(MatriceConfusion m)
{
    int denom = m.TP + m.FN;
    if (denom == 0)
    {
        return 0.0;
    }
    return (double)m.TP / denom;
}

double matrice_f1_score(MatriceConfusion m)
{
    double prec = matrice_precision(m);
    double rap = matrice_rappel(m);
    if (prec + rap == 0.0)
    {
        return 0.0;
    }
    return 2.0 * (prec * rap) / (prec + rap);
}

