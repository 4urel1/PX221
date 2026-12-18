#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "dataset.h"
#include "perceptron.h"

int main(int argc, char *argv[])
{
    if (argc<2)
    {
        printf("erreur\n");
        return 1;
    }
    char *fichiers=argv[1];
    int epoques=1000;
    double lr=0.1;
    double train_ratio=1.0;
    int normalisation=0;

    if (argc > 2)
    {
        epoques = atoi(argv[2]);
    }

    if (argc > 3)
    {
        lr = atof(argv[3]);
    }

    if (argc > 4)
    {
        train_ratio = atof(argv[4]);
    }

    if (argc > 5)
    {
        normalisation = atoi(argv[5]);
    }


    srand(time(NULL));
    Dataset *d= dataset_charger_csv(fichiers);
    
    if (d==NULL)
    {
        printf("ERREUR\n");
        return 1;
    }

    printf("Nombre d'exemples: %d\n", d->n);
    printf("Nombre de caractéristiques: %d\n", d->dim);
    Dataset *train = NULL;
    Dataset *test = NULL;

    if (train_ratio < 1.0)
    {
        if (dataset_split(d, train_ratio, &train, &test) != 0)
        {
            printf("ERREUR split\n");
            dataset_free(d);
            return 1;
        }
        printf("Split : %d train / %d test\n", train->n, test->n);
    }
    else
    {
        train = d;
    }
    if (normalisation == 1)
{

    Normalisation *norm = calcul_parametres(train);
    if(norm==NULL)
    {
        printf("Erreur");
        dataset_free(d);
    if(train_ratio < 1.0)
    {
        dataset_free(train);
        dataset_free(test);
        
    }
        return 1;
    }
    application_en_place(train, norm);
    if (test != NULL)
    {
        application_en_place(test, norm);
    }
    liberation_parametres_normalisation(norm);
}



    Perceptron *p = perceptron_create(d->dim, lr);

    if (p == NULL)
    {
        printf("ERREUR\n");
        if (test != NULL)
        {
            dataset_free(train);
            dataset_free(test);
        }
        dataset_free(d);
        return 1;
    }

    printf("accuracy train avant entrainement: %.2f\n", perceptron_accuracy(p, train));
    perceptron_entrainer(p, train, epoques);

    printf("accuracy train apres entrainement: %.2f\n", perceptron_accuracy(p, train));
    if (test != NULL)
    {
        printf("accuracy test apres entrainement: %.2f\n", perceptron_accuracy(p, test));

        int classe_positive = 1; 
        MatriceConfusion mc = calculer_matrice_confusion(p, test, classe_positive);

        printf("\nMatrice de confusion (classe positive = %d) :\n", classe_positive);
        printf("  TP = %d | FN = %d\n", mc.TP, mc.FN);
        printf("  FP = %d | TN = %d\n", mc.FP, mc.TN);
        printf("Accuracy  : %.4f\n", matrice_accuracy(mc));
        printf("Precision : %.4f\n", matrice_precision(mc));
        printf("Rappel    : %.4f\n", matrice_rappel(mc));
        printf("F1-score  : %.4f\n\n", matrice_f1_score(mc));
    }

    for (int k = 0; k < p->dim; k++)
    {
        printf("poids %d : %f\n", k, p->weights[k]);
    }
    printf("le biais est: %f\n", p->biais);

    perceptron_free(p);
    if (test != NULL)
    {
        dataset_free(train);
        dataset_free(test);
    }
    dataset_free(d);

    return 0;

}
