#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "jeu_de_base.c"
#include "jeu_avance.c"
#include "charger_partie.c"
#include "afficher_regle.c"

int main() {
    int choix;

    printf("=== Bienvenue dans le menu du jeu Mastermind ===\n");
    printf("Tapez 1 pour le jeu de base\n");
    printf("Tapez 2 pour le jeu avance\n");
    printf("Tapez 3 pour charger une partie\n");
    printf("Tapez 4 pour les regles du jeu\n");
    printf("Tapez 5 pour quitter\n");
    printf("Votre choix : ");
    scanf("%d", &choix); 

    if (choix == 1) {
        printf("Vous avez choisi le jeu de base.\n");
        
    } 
    else if (choix == 2) {
        printf("Vous avez choisi le jeu avance.\n");
        
    } 
    else if (choix == 3) {
        printf("Chargement de la partie...\n");
        
    } 
    else if (choix == 4) {
        printf("Regles du jeu : Trouver la combinaison secrete en un minimum d'essais.\n");
        
    } 
    else if (choix == 5) {
        printf("Au revoir !\n");
        exit(0); 
    } 
    else {
        printf("Choix invalide, veuillez recommencer.\n");
    }

    return 0;
}
