#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <time.h>
#include "rng.h"
#include "affichage_console.h"
#define N 8
#define P 8

void remplirMatrice(int tab[N][P])
{
    int i, j;
    for (i = 0; i < N; i++)
    {
        for (j = 0; j < P; j++)
        {
            tab[i][j] = rng_range(5);
        }
    }
}

void afficherMatrice(int tab[N][P])
{
    int i, j;
    for (i = 0; i < N; i++)
    {
        for (j = 0; j < P; j++)
        {
            printf("%3d", tab[i][j]);
        }
        printf("\n");
    }
}

void afficherPlateau(int tab[N][P])
{
    int i, j;
    char symbole[5] = {'*', '#', '&', '=', '$'};
    int couleurs[5] = {LIGHTBLUE, YELLOW, LIGHTMAGENTA, LIGHTRED, LIGHTGREEN};

    set_color(LIGHTGRAY, BLACK);
    printf("+");
    for (j = 0; j < P; j++)
    {
        printf("---+");
    }
    printf("\n");

    for (i = 0; i < N; i++)
    {
        set_color(LIGHTGRAY, BLACK);
        printf("|");
        for (j = 0; j < P; j++)
        {
            int v = tab[i][j];
            set_color(couleurs[v], BLACK);
            printf(" %c ", symbole[v]);
            set_color(LIGHTGRAY, BLACK);
            printf("|");
        }
        printf("\n");

        printf("+");
        for (j = 0; j < P; j++)
        {
            printf("---+");
        }
        printf("\n");
    }

    set_color(LIGHTGRAY, BLACK);
}
void RazLigneColonne(int tab[N][P],int l,int c)
{
    int i,j;
     for (i = 0; i < N; i++)
    {
       tab[i][c]=0;
    }
     
     for (j = 0; j < P; j++)
        
    {
      tab[l][j]=0;
    }
}
void decalerTab(int tab[N][P])
{
    int i,j;
    for(i = N-1 ;i>0;i--)
    {
        for(j=0 ;j<P;j++)
        {
            tab[i][j]= tab[i-1][j] ;
        }
    }
    for (j = 0; j < P; j++)
        
    {
      tab[i][j]=0;
    }
}
int main()
{
    int tab[N][P];
    rng_seed((uint64_t)time(NULL));

    remplirMatrice(tab);
    afficherMatrice(tab);
    afficherPlateau(tab);
    printf("\n");
    afficherMatrice(tab);
    afficherPlateau(tab);
    printf("\n");
    decalerTab(tab);
    afficherMatrice(tab);
    afficherPlateau(tab);

    return 0;
}