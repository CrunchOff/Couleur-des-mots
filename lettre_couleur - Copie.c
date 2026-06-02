#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Codes ANSI pour les couleurs du terminal
#define RESET "\033[0m"
#define RED "\033[31m"
#define GREEN "\033[32m"
#define YELLOW "\033[33m"
#define BLUE "\033[34m"
#define MAGENTA "\033[35m"
#define CYAN "\033[36m"
#define WHITE "\033[37m"
#define BOLD "\033[1m"

// Structure pour stocker une combinaison
typedef struct {
    char lettre;
    int couleur_id;
    char couleur_nom[20];
    char couleur_code[20];
    char mot[100];
} Combinaison;

// Liste de couleurs disponibles
const char* couleurs_noms[] = {
    "Rouge", "Vert", "Jaune", "Bleu", "Magenta", "Cyan", "Blanc"
};

const char* couleurs_codes[] = {
    RED, GREEN, YELLOW, BLUE, MAGENTA, CYAN, WHITE
};

#define NB_COULEURS 7

// Liste de mots d'exemple (peut être étendue)
const char* mots_exemple[] = {
    "Amour", "Beauté", "Courage", "Danse", "Étoile",
    "Feu", "Grâce", "Harmonie", "Inspiration", "Joie",
    "Kaléidoscope", "Liberté", "Musique", "Nature", "Onde",
    "Poésie", "Quête", "Rêve", "Soleil", "Transformation",
    "Univers", "Vague", "Whisper", "eXpression", "Zénitude",
    "Aurore", "Brise", "Couleur", "Douceur", "Écho"
};

#define NB_MOTS 30

// Fonction pour obtenir un mot aléatoire
const char* get_mot_aleatoire() {
    return mots_exemple[rand() % NB_MOTS];
}

// Fonction pour afficher une combinaison avec couleurs
void afficher_combinaison(Combinaison comb) {
    printf("%s%s%c %s%s - %s%s\n",
        comb.couleur_code, 
        BOLD,
        comb.lettre,
        comb.couleur_nom,
        RESET,
        comb.couleur_code,
        comb.mot);
    printf(RESET);
}

// Fonction pour afficher un tableau de combinaisons
void afficher_tableau(Combinaison* combinaisons, int taille) {
    printf("\n%s%s=== COMBINAISONS LETTRE + COULEUR ===%s\n\n", BOLD, CYAN, RESET);
    for (int i = 0; i < taille; i++) {
        afficher_combinaison(combinaisons[i]);
    }
    printf("\n");
}

// Fonction pour générer toutes les combinaisons
int generer_combinaisons(Combinaison* combinaisons) {
    int index = 0;
    char lettres[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
    
    for (int i = 0; i < 26; i++) {
        for (int j = 0; j < NB_COULEURS; j++) {
            combinaisons[index].lettre = lettres[i];
            combinaisons[index].couleur_id = j;
            strcpy(combinaisons[index].couleur_nom, couleurs_noms[j]);
            strcpy(combinaisons[index].couleur_code, couleurs_codes[j]);
            strcpy(combinaisons[index].mot, get_mot_aleatoire());
            index++;
        }
    }
    return index;
}

// Mode interactif : afficher les combinaisons une par une
void mode_interactif(Combinaison* combinaisons, int taille) {
    printf("%s%s=== MODE INTERACTIF ===%s\n", BOLD, YELLOW, RESET);
    printf("Appuyez sur ENTER pour afficher chaque combinaison...\n\n");
    
    for (int i = 0; i < taille; i++) {
        afficher_combinaison(combinaisons[i]);
        getchar();
    }
}

// Mode liste : afficher toutes les combinaisons
void mode_liste(Combinaison* combinaisons, int taille) {
    afficher_tableau(combinaisons, taille);
}

// Mode recherche : chercher par lettre
void mode_recherche(Combinaison* combinaisons, int taille) {
    printf("%s%s=== RECHERCHE PAR LETTRE ===%s\n", BOLD, GREEN, RESET);
    printf("Quelle lettre cherchez-vous? (A-Z): ");
    
    char lettre;
    scanf("%c", &lettre);
    lettre = (lettre >= 'a' && lettre <= 'z') ? lettre - 32 : lettre;
    
    printf("\n%sCombinaisons pour la lettre %c:%s\n\n", BOLD, lettre, RESET);
    
    int trouve = 0;
    for (int i = 0; i < taille; i++) {
        if (combinaisons[i].lettre == lettre) {
            afficher_combinaison(combinaisons[i]);
            trouve++;
        }
    }
    
    if (trouve == 0) {
        printf("%sAucune combinaison trouvée!%s\n", RED, RESET);
    } else {
        printf("%s%sTrouvé: %d combinaison(s)%s\n", BOLD, CYAN, trouve, RESET);
    }
}

// Mode couleur : chercher par couleur
void mode_couleur(Combinaison* combinaisons, int taille) {
    printf("%s%s=== RECHERCHE PAR COULEUR ===%s\n", BOLD, MAGENTA, RESET);
    printf("\nCouleurs disponibles:\n");
    for (int i = 0; i < NB_COULEURS; i++) {
        printf("  %d. %s\n", i + 1, couleurs_noms[i]);
    }
    printf("Choisissez (1-%d): ", NB_COULEURS);
    
    int choix;
    scanf("%d", &choix);
    choix--;
    
    if (choix < 0 || choix >= NB_COULEURS) {
        printf("%sChoix invalide!%s\n", RED, RESET);
        return;
    }
    
    printf("\n%sCombinaisons de couleur %s:%s\n\n", BOLD, couleurs_noms[choix], RESET);
    
    for (int i = 0; i < taille; i++) {
        if (combinaisons[i].couleur_id == choix) {
            afficher_combinaison(combinaisons[i]);
        }
    }
}

// Menu principal
void afficher_menu() {
    printf("%s%s╔════════════════════════════════════════╗%s\n", BOLD, CYAN, RESET);
    printf("%s║  LETTRE + COULEUR + MOT               ║%s\n", BOLD, CYAN);
    printf("%s╚════════════════════════════════════════╝%s\n\n", BOLD, CYAN, RESET);
    printf("1. Afficher toutes les combinaisons\n");
    printf("2. Mode interactif (une par une)\n");
    printf("3. Rechercher par lettre\n");
    printf("4. Rechercher par couleur\n");
    printf("5. Régénérer les mots aléatoires\n");
    printf("6. Quitter\n");
    printf("\nChoisissez une option (1-6): ");
}

int main() {
    srand(time(NULL));
    
    // Allocation de la mémoire pour les combinaisons
    Combinaison* combinaisons = (Combinaison*)malloc(26 * NB_COULEURS * sizeof(Combinaison));
    
    if (combinaisons == NULL) {
        printf("%sErreur d'allocation mémoire!%s\n", RED, RESET);
        return 1;
    }
    
    // Générer les combinaisons initiales
    int taille = generer_combinaisons(combinaisons);
    
    int choix;
    int continuer = 1;
    
    while (continuer) {
        printf("\n");
        afficher_menu();
        scanf("%d", &choix);
        getchar(); // Consommer le '\n'
        
        switch (choix) {
            case 1:
                mode_liste(combinaisons, taille);
                break;
            case 2:
                mode_interactif(combinaisons, taille);
                break;
            case 3:
                mode_recherche(combinaisons, taille);
                break;
            case 4:
                mode_couleur(combinaisons, taille);
                break;
            case 5:
                printf("%sRégénération des mots aléatoires...%s\n", YELLOW, RESET);
                taille = generer_combinaisons(combinaisons);
                printf("%sFait!%s\n", GREEN, RESET);
                break;
            case 6:
                printf("%sAu revoir!%s\n", CYAN, RESET);
                continuer = 0;
                break;
            default:
                printf("%sOption invalide!%s\n", RED, RESET);
        }
    }
    
    free(combinaisons);
    return 0;
}
