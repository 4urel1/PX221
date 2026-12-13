#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "dataset.h"
#include "perceptron.h"

int main(void)
{
    /* Initialisation unique du générateur aléatoire */
    srand((unsigned int)time(NULL));

    /* 1. Chargement du dataset */
    Dataset *d = dataset_charger_csv("data/champignons200.csv");
    if (d == NULL)
    {
        printf("Erreur : impossible de charger le dataset.\n");
        return 1;
    }
    printf("Dataset charge : %d exemples, dimension %d\n", d->n, d->dim);

    /* 2. Création du perceptron */
    Perceptron *p = perceptron_create(d->dim, 0.001);
    if (p == NULL)
    {
        printf("Erreur : impossible de creer le perceptron.\n");
        dataset_free(d);
        return 1;
    }

    /* 3. Test avant apprentissage */
    printf("\n--- Avant apprentissage ---\n");
    printf("Prediction ligne 0 : %.4f (label reel : %d)\n",
           perceptron_prediction(p, d->X[0]), d->labels[0]);

    /* 4. Test d'une seule mise a jour (point 1) */
    perceptron_uppdate(p, d->X[0], d->labels[0]);
    printf("\n--- Apres 1 seule mise a jour sur ligne 0 ---\n");
    printf("Biais : %.6f | Nouvelle prediction ligne 0 : %.4f\n",
           p->biais, perceptron_prediction(p, d->X[0]));

    /* 5. Test de l'entrainement complet avec melange (points 2 et 3) */
    int epoques = 100;
    perceptron_entrainer(p, d, epoques);

    printf("\n--- Apres entrainement (%d epoques) ---\n", epoques);
    printf("Biais final : %.4f\n", p->biais);
    printf("Poids finaux :");
    for (int k = 0; k < p->dim; k++)
    {
        printf(" w%d=%.4f", k, p->weights[k]);
    }
    printf("\n");

    /* 6. Verification sur les 5 premiers exemples et calcul du taux de reussite + appel de la fonction accuracy */
    int corrects = 0;
    printf("accuracy (fonction) = %.4f\n", accuracy(p, d));
    printf("accuracy (boucle)   = %.4f\n", (double)corrects / d->n);

     printf("\nApercu sur 5 exemples (apres melange) :\n");
    for (int i = 0; i < 5 && i < d->n; i++)
    {
        double pred = perceptron_prediction(p, d->X[i]);
        int classe = (pred >= 0.5) ? 1 : 0;
        printf("Exemple %d : pred = %.4f (classe %d) | reel = %d\n",
               i, pred, classe, d->labels[i]);
    }
    for (int i = 0; i < d->n; i++)
    {
        double pred = perceptron_prediction(p, d->X[i]);
        int classe = (pred >= 0.5) ? 1 : 0;
        if (classe == d->labels[i])
        {
            corrects++;
        }
    }
    printf("\nTaux de reussite sur le dataset : %d/%d (%.2f%%)\n",
           corrects, d->n, (100.0 * corrects) / d->n);

    /* 7. Liberation memoire */
    perceptron_free(p);
    dataset_free(d);

    return 0;
}
