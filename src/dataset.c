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

/* Point 4 : Allouer le Dataset */
    Dataset *d = dataset_create(n, dim);
    if (d == NULL)
    {
        fclose(fichier);
        return NULL;
    }

    /* Point 5 : Remplir le Dataset ligne par ligne */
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
#include <stdio.h>
#include "dataset.h"
#include <stdlib.h>
#include <string.h>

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

    d->X = calloc((size_t)n, sizeof(double *));
    if (d->X == NULL) {
        free(d);
        return NULL;
    }

    for (int i = 0; i < n; i++) {
        d->X[i] = calloc((size_t)dim, sizeof(double));
        if (d->X[i] == NULL) {
            for (int j = 0; j < i; j++) {
                free(d->X[j]);
            }
            free(d->X);
            free(d);
            return NULL;
        }
    }

    d->labels = calloc((size_t)n, sizeof(int));
    if (d->labels == NULL) {
        dataset_free(d);
        return NULL;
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

/*etape 2*/
int count_features(const char *line){
    int compte = 0;
    while (*line != '\0' && *line != '\n') {
        if (*line== ',') {
            compte++;
            
        }
        line++;
    }
    return compte;
}

Dataset *dataset_load(const char *filename) {

    /* 1. ouvrir le fichier ; si fopen retourne NULL -> retourner NULL */
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        return NULL;
    }
    /* 2. lire la première ligne avec fgets ; si échec -> libérer la mémoire et retourner NULL */
    char line[1024];
if (fgets(line, sizeof(line), file) == NULL) {
    fclose(file);
    return NULL;
}
/* 3. compter le nb de vigurles; si le nombre est égal ou inferieur à 0 -> fermer le fichier et retourner NULL */
   int dim = count_features(line);
if (dim <= 0) {
    fclose(file);
    return NULL; 
   
}
/* 4. n = compter le nombre de lignes restantes dans le fichier ; si echec -> libérer la mémoire et retourner NULL */
/* vérifier en relisant le fichier que chaque ligne a le bon nombre de colonnes; si echec -> libérer la mémoire et retourner NULL */
rewind(file);
int n = 0;
while (fgets(line, sizeof(line), file) != NULL) {
    if (line[0] != '\n' && line[0] != '\0') {
        n++;
    }
}
if (n == 0) {
    fclose(file);
    return NULL;
}
/* 5. créer le dataset avec les dimensions (n et dim); si echec -> libérer la mémoire et retourner NULL */
Dataset *d = dataset_create(n, dim);
if (d == NULL) {
    fclose(file);
    return NULL;
}
/* 6 fermer le fichier et libérer la mémoire allouée par des erreurs; si echec -> libérer la mémoire et retourner NULL */   

fclose(file);
dataset_free(d);
return NULL;
}
 
    
