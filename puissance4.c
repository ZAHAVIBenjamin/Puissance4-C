
// jouer transforme en 1 si j1
//       trasnforme en 2 si j2 (ou bot)

// verifier dans tous les sens
// a chaque coup

// joueur suivant ou declarer vainqueur

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define COLONNE 7
#define LIGNE 6
#define ETATVIDE 0
#define ETATROUGE 1
#define ETATJAUNE 2
#define OBECTIF 4


// ----------------------------------------------------initialiser grille
void initialiser_grille(int grille[LIGNE][COLONNE])
{
    
    for (int i = 0; i < LIGNE; i=i+1)
    {
        for (int j = 0; j < COLONNE; j=j+1)
        {
            grille[i][j] = 0;
        }
    }
}

// ----------------------------------------------------Print grille

void printgrilleDec(int grille[LIGNE][COLONNE])
{
    int valeurTabY = 0;
    for (int i = 0; i < COLONNE; i++)
    {
        printf("\033[32;01m| %d |\033[00m", valeurTabY);
        valeurTabY = valeurTabY + 1;
    }
    printf("\n");   
    for (int i = 0; i < LIGNE; i=i+1)
    {    
        for (int j = 0; j < COLONNE; j=j+1)
        {        
            if (grille[i][j] == ETATVIDE)
            {
                printf("\033[34;01m| . |\033[00m");
            }
            else if (grille[i][j] == ETATROUGE)
            {
            printf("\033[41;01m| R |\033[00m");
            }
            else if (grille[i][j ]== ETATJAUNE)
            {
                printf("\033[42;01m| J |\033[00m");
            }

        }
        printf("\n");
    }
}

//--------------------------------------------- verification de victoire

int verification (int grille[LIGNE][COLONNE], int joueur)
{
    // verification horizontale
    for (int i = 0; i < LIGNE; i++)
    {
        for (int j = 0; j < COLONNE - OBECTIF + 1; j++)
        {
            if (grille[i][j] == joueur && grille[i][j + 1] == joueur && grille[i][j + 2] == joueur && grille[i][j + 3] == joueur)
            {
                return 1; 
            }
        }
    }
    // verification vertical
    for (int i = 0; i < COLONNE; i++)
    {
        for (int j = 0; j < LIGNE - OBECTIF + 1; j++)
        {
            if (grille[j][i] == joueur && grille[j + 1][i] == joueur && grille[j + 2][i] == joueur && grille[j + 3][i] == joueur)
            {
                return 1;
            }
        }
    }
    // verification diagonal decsendante
    for (int i = 0; i < LIGNE - OBECTIF + 1; i++)
    {
        for (int j = 0; j < COLONNE - OBECTIF + 1; j++)
        {
            if (grille[i][j] == joueur && grille[i + 1][j + 1] == joueur && grille[i + 2][j + 2] == joueur && grille[i + 3][j + 3] == joueur)
            {
                return 1;
            }
        }
    }
    // verification diagonal montante
    for (int i = OBECTIF - 1; i < LIGNE; i++)
    {
        for (int j = 0; j < COLONNE - OBECTIF + 1; j++)
        {
            if (grille[i][j] == joueur && grille[i - 1][j + 1] == joueur && grille[i - 2][j + 2] == joueur && grille[i - 3][j + 3] == joueur)
            {
                return 1;
            }
        }
    }
    return 0;
}

// ----------------------------------------------jouer un coup

int jouer(int grille[LIGNE][COLONNE], int joueur)
{
    int colonne_choisie = 0;
    int coupValider = 0;
    
    while (coupValider != 1)
    {
        printf("\033[32;01m                                          Choississez une colonne entre 0 et 6 \n \033[00m");
        scanf("%d",&colonne_choisie);
        
        if (colonne_choisie >= 0 && colonne_choisie < COLONNE)
        {
            int ligne_trouvee = -1; 
            for (int i = LIGNE - 1; i >= 0; i--) 
            {
                if (grille[i][colonne_choisie] == ETATVIDE)
                {
                    ligne_trouvee = i;
                    break;
                }
            }
            if (ligne_trouvee != -1)
            {
                grille[ligne_trouvee][colonne_choisie] = joueur;
                coupValider = 1;
            }
            else
            {
                printf("\033[41;01m                                          Cette colonne est pleine.\n \033[00m");
            }
        } 
        else 
        {
            printf("\033[41;01m                                          Colonne invalide (doit etre entre 0 et %d).\n \033[00m", COLONNE - 1);
        }
    }
    return 1;
}

// --------------------------------------un tour

int tour(int grille[LIGNE][COLONNE], int joueur)
{   
    int result = 0;
    printgrilleDec(grille);
    jouer(grille, joueur);
    result = verification(grille, joueur);
    if (result == 1)
    {
        return joueur;
    }
    return 0;
}

// ---------------------------------fonction principal

int main() 
{
    int pointMax = 0;
    int scoreRouge = 0;
    int scoreJaune = 0;
    int grille[LIGNE][COLONNE];
    
    printf("\033[32;01m                                                 En combien de point voulez-vous jouer ?\n");
    printf("                                                 Entrez un nombre : \033[00m");
    
    if (scanf("%d", &pointMax) != 1 || pointMax <= 0) {
        printf("\n\033[31;01m                                                 Erreur de saisie. Le point maximum doit être un entier positif.\033[00m\n");
        return 1;
    }
    
    int premierJoueurManche = ETATROUGE; 

    while (scoreRouge < pointMax && scoreJaune < pointMax)
    {
        initialiser_grille(grille);
        int joueur_actuel = premierJoueurManche; 
        int victoire = 0;
        int coups_joues = 0;
        int max_coups = LIGNE * COLONNE;

        printf("\n\033[33;01m                                                 --- Nouvelle Manche ---\033[00m\n");
        printf("                                                 Le joueur %s commence.\n", (joueur_actuel == ETATROUGE) ? "ROUGE (J1)" : "JAUNE (J2)");
        
        while (victoire == 0 && coups_joues < max_coups)
        { 
            victoire = tour(grille, joueur_actuel);
            coups_joues++;
            if (victoire == 0) {
                joueur_actuel = (joueur_actuel == ETATROUGE) ? ETATJAUNE : ETATROUGE;
            } 
        }
        if (victoire == ETATROUGE)
        {
            scoreRouge++;
            printgrilleDec(grille);
            printf("\n\033[32;01m                                                 Bravo ! Victoire du joueur ROUGE (J1) !\033[00m\n");
            premierJoueurManche = ETATJAUNE;
        }
        else if (victoire == ETATJAUNE)
        { 
            scoreJaune++;
            printgrilleDec(grille);
            printf("\n\033[32;01m                                                 Bravo ! Victoire du joueur JAUNE (J2) !\033[00m\n");
            premierJoueurManche = ETATROUGE;
        } 
        else if (coups_joues == max_coups)
        {
             printf("\033[33;01m\n                                                 Match nul ! Grille pleine. Aucun point marqué.\033[00m\n");
        }
        printf("\033[32;01m                                                 --- Score Actuel ---\n");
        printf("                                                 Score ROUGE (J1) : %d point(s)\n", scoreRouge);
        printf("                                                 Score JAUNE (J2) : %d point(s)\n\033[00m\n", scoreJaune);
        
    }
    printf("\n\033[31;01m                                                 ===================================\n");
    if (scoreRouge > scoreJaune) {
        printf("                                                 GAME OVER : JOUEUR ROUGE (J1) GAGNE LA PARTIE !\n");
    } else {
        printf("                                                 GAME OVER : JOUEUR JAUNE (J2) GAGNE LA PARTIE !\n");
    }
    printf("                                                 ===================================\033[00m\n");
    
    return 0;
}