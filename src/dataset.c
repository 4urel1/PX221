#include "dataset.h"
#include <stdlib.h>
#include <stdio.h>

Dataset *dataset_create(int n, int dim) {
    if (n <= 0 || dim <= 0) {
        return NULL;
    }

    Dataset *d = malloc(sizeof(Dataset));
    if (d == NULL) {
        return NULL;
    }

    d->n = n;
    d->dim = dim;
    d->X = NULL;
    d->labels = NULL;

    d->X = malloc((size_t)n * sizeof(double *));
    if (d->X == NULL) {
        free(d);
        return NULL;
    }

    for (int i = 0; i < n; i++) {
        d->X[i] = malloc((size_t)dim * sizeof(double));
        if (d->X[i] == NULL) {
            for (int j = 0; j < i; j++) {
                free(d->X[j]);
            }
            free(d->X);
            free(d);
            return NULL;
        }
        for (int j = 0; j < dim; j++) {
            d->X[i][j] = 0.0;
        }
    }

    d->labels = malloc((size_t)n * sizeof(int));
    if (d->labels == NULL) {
        dataset_free(d);
        return NULL;
    }

    for (int i = 0; i < n; i++) {
        d->labels[i] = 0;
    }

    return d;
}

void dataset_free(Dataset *d) {
    if (d == NULL) {
        return;
    }

    if (d->X != NULL) {
        for (int i = 0; i < d->n; i++) {
            free(d->X[i]);
        }
        free(d->X);
    }

    free(d->labels);
    free(d);
}

Dataset *dataset_charger_csv(const char *chemin) {
    if (chemin == NULL) {
        return NULL;
    }

    FILE *fichier = fopen(chemin, "r");
    if (fichier == NULL) {
        return NULL;
    }
int i = 0;
    int c = fgetc(fichier);

    while (c != '\n' && c != EOF)
    {
        if (c == ',')
        {
            i = i + 1;
        }
        c = fgetc(fichier);
    }
    int dim = i;
    printf("dim = %d\n", dim);

    if (dim <= 0)
    {
        fclose(fichier);
        return NULL;
    }
rewind(fichier);

    int n = 0;
    int ligne_vide = 1;
    c = fgetc(fichier);

    while (c != EOF)
    {
        if (c == '\n')
        {
            if (ligne_vide == 0)
            {
                n = n + 1;
                ligne_vide = 1;
            }
        }
        else if (c != '\r' && c != ' ' && c != '\t')
        {
            ligne_vide = 0;
        }
        c = fgetc(fichier);
    }

    if (ligne_vide == 0)
    {
        n = n + 1;
    }

    printf("n = %d\n", n);

    if (n <= 0)
    {
        fclose(fichier);
        return NULL;
    }
    Dataset *d = dataset_create(n, dim);
    if (d == NULL)
    {
        fclose(fichier);
        return NULL;
    }

    rewind(fichier);

    for (int ligne = 0; ligne < n; ligne = ligne + 1)
    {
        for (int col = 0; col < dim; col = col + 1)
        {
            if (fscanf(fichier, "%lf", &d->X[ligne][col]) != 1)
            {
                dataset_free(d);
                fclose(fichier);
                return NULL;
            }

            c = fgetc(fichier);
            while (c == ' ' || c == '\t')
            {
                c = fgetc(fichier);
            }
            if (c != ',')
            {
                dataset_free(d);
                fclose(fichier);
                return NULL;
            }
        }

        if (fscanf(fichier, "%d", &d->labels[ligne]) != 1)
        {
            dataset_free(d);
            fclose(fichier);
            return NULL;
        }

        c = fgetc(fichier);
        while (c == ' ' || c == '\t' || c == '\r')
        {
            c = fgetc(fichier);
        }
        if (c != '\n' && c != EOF)
        {
            dataset_free(d);
            fclose(fichier);
            return NULL;
        }
    }
    fclose(fichier);
    return d;

    fclose(fichier);
    return NULL;
}

void dataset_melanger(Dataset *d)
{
    if (d == NULL || d->n<2)
    {
        return;
    }
    for (int i=d->n-1; i>0; i--)
    {
        int j= rand()%(i+1);
        double *tmp;
            tmp = d->X[i];
        d->X[i] = d->X[j];
        d->X[j] = tmp;
        int tmp_label = d->labels[i];
        d->labels[i] = d->labels[j];
        d->labels[j] = tmp_label;

    }
}

int dataset_split(Dataset *d, double ratio, Dataset **train, Dataset **test)
{
    if (d == NULL || train == NULL || test == NULL || ratio <= 0.0 || ratio >= 1.0)
    {
        return -1;
    }

    int n_train = (int)(d->n * ratio);
    int n_test = d->n - n_train;

    if (n_train <= 0 || n_test <= 0)
    {
        return -1;
    }

    Dataset *tr = dataset_create(n_train, d->dim);
    if (tr == NULL)
    {
        return -1;
    }

    Dataset *te = dataset_create(n_test, d->dim);
    if (te == NULL)
    {
        dataset_free(tr);
        return -1;
    }
    for (int i = 0; i < n_train; i++)
    {
        tr->labels[i] = d->labels[i];
        for (int j = 0; j < d->dim; j++)
        {
            tr->X[i][j] = d->X[i][j];
        }
    }
    for (int i = 0; i < n_test; i++)
    {
        te->labels[i] = d->labels[n_train + i];
        for (int j = 0; j < d->dim; j++)
        {
            te->X[i][j] = d->X[n_train + i][j];
        }
    }

    *train = tr;
    *test = te;

    return 0;
}


void liberation_parametres_normalisation(Normalisation *n)
{
    if (n==NULL)
    {
        return;
    }
    free(n->min);
    free(n->max);
    free(n);
}

Normalisation *calcul_parametres(Dataset *d)
{
    if (d == NULL || d->n <= 0 || d->dim <= 0)
    {
        return NULL;
    }
    Normalisation *n = malloc(sizeof(Normalisation));
    if (n==NULL)
    {
        return NULL;
    }
    n->dim = d->dim;
    n->min = malloc(d->dim*sizeof(double));
    n->max = malloc(d->dim*sizeof(double));
     if (n->min == NULL || n->max == NULL)
    {
        liberation_parametres_normalisation(n);
        return NULL;
    }

    for(int j=0; j<=d->dim-1; j++)
    {
        n->min[j]=d->X[0][j]; 
        n->max[j]=d->X[0][j];
        for(int i=1; i<=d->n-1; i++)
        {
            if(d->X[i][j]<n->min[j])
            {
               n->min[j]=d->X[i][j];
            }

            if(d->X[i][j]>n->max[j])
            {
                n->max[j]=d->X[i][j];
            }
        }
    }
    return n;
}


void application_en_place(Dataset *d, Normalisation *n)
{
    if (d==NULL || n==NULL || d->dim != n->dim)
    {
        return;
    }
    for(int j=0; j<=d->dim-1; j++)
    {
        double ecart= n->max[j] - n->min[j];
        for (int i=0; i<=d->n-1; i++)
        {
            if(ecart == 0.0)
            {
                d->X[i][j]=0.0;
            }
            else
            {
                d->X[i][j] = (d->X[i][j] - n->min[j]) /ecart;
            }
        }
    }
}
