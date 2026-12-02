#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_DEPENSES 100
#define FICHIER_SAUVEGARDE "depenses.txt"

void sauvegarder_depenses(const char *nom_fichier, int nb_depenses,
                          int jour[], int mois[], int annee[],
                          char achat[][50], int prix[])
{
    FILE *f = fopen(nom_fichier, "w");
    if (f == NULL)
    {
        printf("Erreur : impossible d'ecrire dans %s\n", nom_fichier);
        return;
    }

    fprintf(f, "%d\n", nb_depenses);
    for (int i = 0; i < nb_depenses; i++)
    {
        fprintf(f, "%d %d %d %s %d\n", jour[i], mois[i], annee[i], achat[i], prix[i]);
    }

    fclose(f);
}

int charger_depenses(const char *nom_fichier, int jour[], int mois[], int annee[],
                     char achat[][50], int prix[], int max_depenses)
{
    FILE *f = fopen(nom_fichier, "r");
    if (f == NULL)
    {
        return 0;
    }

    int nb = 0;
    if (fscanf(f, "%d", &nb) != 1)
    {
        fclose(f);
        return 0;
    }

    if (nb > max_depenses)
    {
        nb = max_depenses;
    }

    for (int i = 0; i < nb; i++)
    {
        if (fscanf(f, "%d %d %d %49s %d", &jour[i], &mois[i], &annee[i], achat[i], &prix[i]) != 5)
        {
            fclose(f);
            return i;
        }
    }

    fclose(f);
    return nb;
}

int main()
{
    int i, choix;
    int prix[MAX_DEPENSES], jour[MAX_DEPENSES], mois[MAX_DEPENSES], annee[MAX_DEPENSES];
    int nb_depenses = 0;
    int total_jour = 0, total_semaine = 0, total_mois = 0, total_annee = 0;
    char achat[MAX_DEPENSES][50];
    int p_tmp;
    char achat_tmp[50];

    time_t maintenant = time(NULL);
    struct tm *date_sys = localtime(&maintenant);
    int jour_actuel = date_sys->tm_mday;
    int mois_actuel = date_sys->tm_mon + 1;
    int annee_actuelle = (date_sys->tm_year + 1900) % 100;

    nb_depenses = charger_depenses(FICHIER_SAUVEGARDE, jour, mois, annee, achat, prix, MAX_DEPENSES);

    do {
        printf("--- MENU ---\n");
        printf("1. Ajouter une depense\n");
        printf("2. Voir les depenses du jour\n");
        printf("3. Voir les depenses de la semaine\n");
        printf("4. Voir les depenses du mois\n");
        printf("5. Voir les depenses de l'annee\n");
        printf("6. Voir l'historique\n");
        printf("7. Quitter\n\n");
        printf("Quel est votre choix: ");
        scanf("%d", &choix);

        if (choix == 1)
        {
            printf("Achat: ");
            scanf("%49s", achat_tmp);
            printf("Prix: ");
            scanf("%d", &p_tmp);

            if (nb_depenses < MAX_DEPENSES)
            {
                jour[nb_depenses] = jour_actuel;
                mois[nb_depenses] = mois_actuel;
                annee[nb_depenses] = annee_actuelle;
                prix[nb_depenses] = p_tmp;
                strcpy(achat[nb_depenses], achat_tmp);
                nb_depenses++;

                sauvegarder_depenses(FICHIER_SAUVEGARDE, nb_depenses, jour, mois, annee, achat, prix);
                printf("Depense enregistree et sauvegardee (%02d/%02d/%02d) !\n\n", jour_actuel, mois_actuel, annee_actuelle);
            }
            else
            {
                printf("Historique plein !\n\n");
            }
        }
        else if (choix == 2)
        {
            total_jour = 0;
            printf("--- Depenses du jour (%02d/%02d/%02d) ---\n\n", jour_actuel, mois_actuel, annee_actuelle);
            for (i = 0; i < nb_depenses; i++)
            {
                if (jour[i] == jour_actuel && mois[i] == mois_actuel && annee[i] == annee_actuelle)
                {
                    printf("%s | %d\n", achat[i], prix[i]);
                    total_jour += prix[i];
                }
            }
            printf("Total du jour: %d\n\n", total_jour);
        }
        else if (choix == 3)
        {
            total_semaine = 0;
            printf("--- Depenses des 7 derniers jours ---\n\n");
            for (i = 0; i < nb_depenses; i++)
            {
                struct tm d_dep = {0};
                d_dep.tm_mday = jour[i];
                d_dep.tm_mon = mois[i] - 1;
                d_dep.tm_year = (2000 + annee[i]) - 1900;
                d_dep.tm_hour = 12;

                time_t t_dep = mktime(&d_dep);
                double diff_jours = difftime(maintenant, t_dep) / 86400.0;

                if (diff_jours >= 0.0 && diff_jours < 7.0)
                {
                    printf("%02d/%02d/%02d | %s | %d\n", jour[i], mois[i], annee[i], achat[i], prix[i]);
                    total_semaine += prix[i];
                }
            }
            printf("Total de la semaine: %d\n\n", total_semaine);
        }
        else if (choix == 4)
        {
            total_mois = 0;
            printf("--- Depenses du mois (%02d/%02d) ---\n\n", mois_actuel, annee_actuelle);
            for (i = 0; i < nb_depenses; i++)
            {
                if (mois[i] == mois_actuel && annee[i] == annee_actuelle)
                {
                    printf("%02d/%02d/%02d | %s | %d\n", jour[i], mois[i], annee[i], achat[i], prix[i]);
                    total_mois += prix[i];
                }
            }
            printf("Total du mois: %d\n\n", total_mois);
        }
        else if (choix == 5)
        {
            total_annee = 0;
            printf("--- Depenses de l'annee (20%02d) ---\n\n", annee_actuelle);
            for (i = 0; i < nb_depenses; i++)
            {
                if (annee[i] == annee_actuelle)
                {
                    printf("%02d/%02d/%02d | %s | %d\n", jour[i], mois[i], annee[i], achat[i], prix[i]);
                    total_annee += prix[i];
                }
            }
            printf("Total de l'annee: %d\n\n", total_annee);
        }
        else if (choix == 6)
        {
            printf("--- Historique des depenses ---\n\n");
            if (nb_depenses == 0)
            {
                printf("Aucune depense enregistree\n\n");
            }
            else
            {
                for (i = 0; i < nb_depenses; i++)
                {
                    printf("%d. %02d/%02d/%02d | %s | %d\n", i + 1, jour[i], mois[i], annee[i], achat[i], prix[i]);
                }
                printf("\n");
            }
        }
        else if (choix == 7)
        {
            printf("A plus!\n");
        }
        else
        {
            printf("Choix invalide, veuillez recommencez\n\n");
        }
    } while (choix != 7);

    return 0;
}
