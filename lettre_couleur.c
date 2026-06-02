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

// Dictionnaire de mots par lettre
const char* mots_par_lettre[26][10] = {
    // A
    {"Amour", "Arbre", "Action", "Aurora", "Aventure", "Aube", "Artiste", "Audace", "Amitie", "Automne"},
    // B
    {"Beaute", "Brise", "Bleu", "Bonheur", "Brave", "Brillance", "Berceuse", "Bastion", "Bien", "Baume"},
    // C
    {"Courage", "Couleur", "Ciel", "Chant", "Coeur", "Cascade", "Conscience", "Certitude", "Caresse", "Croissance"},
    // D
    {"Danse", "Douceur", "Desir", "Diamant", "Defi", "Densite", "Decor", "Depuis", "Dechirement", "Dimension"},
    // E
    {"Etoile", "Echo", "Espace", "Energie", "Essence", "Eclat", "Elevation", "Extase", "Eternite", "Elan"},
    // F
    {"Feu", "Fleche", "Fleur", "Fluidite", "Foi", "Flamme", "Forme", "Force", "Frere", "Fusion"},
    // G
    {"Grace", "Geste", "Gloire", "Geometrie", "Glace", "Gratitude", "Grandeur", "Glissement", "Guerison", "Genie"},
    // H
    {"Harmonie", "Horizon", "Humanite", "Hauteur", "Hesitation", "Hilaire", "Haleines", "Horloge", "Humeur", "Histoire"},
    // I
    {"Inspiration", "Illusion", "Innocence", "Ideale", "Instinct", "Illumination", "Image", "Inevitable", "Integrité", "Ironie"},
    // J
    {"Joie", "Jeu", "Jugement", "Jardin", "Jeunesse", "Jaillissement", "Justice", "Jamais", "Jubilation", "Jalousie"},
    // K
    {"Kaledoscope", "Karma", "Klaxon", "Kilo", "Kimono", "Kiwi", "Kayak", "Kermesse", "Kepis", "Kronos"},
    // L
    {"Liberte", "Lumiere", "Lune", "Langage", "Labyrinthe", "Latence", "Legende", "Levitation", "Lien", "Ligne"},
    // M
    {"Musique", "Monde", "Moment", "Meditation", "Miracle", "Manuscrit", "Materiel", "Memoire", "Mouvement", "Mystere"},
    // N
    {"Nature", "Neige", "Nuit", "Nectar", "Niveau", "Nemesis", "Naissance", "Navigation", "Nebuleuse", "Nichee"},
    // O
    {"Onde", "Obsidienne", "Oeil", "Ornement", "Oceane", "Ombre", "Oracle", "Opportunite", "Oubli", "Orgueil"},
    // P
    {"Poesie", "Plage", "Passion", "Pensee", "Palais", "Profondeur", "Passage", "Prisme", "Polarite", "Plenitude"},
    // Q
    {"Quete", "Quiescence", "Quartz", "Quarte", "Quotidien", "Qualite", "Quietude", "Quereleur", "Queestion", "Quisqualis"},
    // R
    {"Reve", "Riviere", "Realite", "Rythme", "Regard", "Reflet", "Resonance", "Renaissance", "Richesse", "Revolte"},
    // S
    {"Soleil", "Silence", "Sagesse", "Sentiment", "Splendeur", "Saphir", "Spirale", "Sublime", "Soulagement", "Sensation"},
    // T
    {"Transformation", "Temps", "Terre", "Toucher", "Tranquillite", "Tempete", "Temple", "Tension", "Terreur", "Tristesse"},
    // U
    {"Univers", "Unicorne", "Urite", "Umber", "Ultime", "Unanimite", "Uniformite", "Union", "Urgence", "Usage"},
    // V
    {"Vague", "Vide", "Vision", "Vertu", "Volonte", "Vestiges", "Vengeance", "Vitesse", "Vie", "Vertex"},
    // W
    {"Wagon", "Watt", "Walkyrie", "Wallon", "Wagner", "Weekend", "Web", "Weltschmerz", "Wampum", "Walser"},
    // X
    {"eXpression", "eXtase", "eXtension", "eXterne", "eXcellence", "eXcitation", "eXemple", "eXemption", "eXhumation", "eXor"},
    // Y
    {"Yaourt", "Yacht", "Yak", "Yang", "Yoga", "Yogi", "Yodel", "Yole", "Yoyo", "Yucca"},
    // Z
    {"Zenitude", "Zero", "Zigzag", "Zone", "Zenith", "Zephyr", "Zele", "Zodiac", "Zoning", "Zoom"}
};

#define MOTS_PAR_LETTRE 10

// Fonction pour obtenir un mot aléatoire pour une lettre donnée
const char* get_mot_aleatoire(char lettre, int couleur_id) {
    int index = lettre - 'A';
    if (index < 0 || index >= 26) {
        return "Mot";
    }
    // Utiliser un index basé sur la lettre et la couleur pour garantir l'unicité
    int mot_index = (index + couleur_id) % MOTS_PAR_LETTRE;
    return mots_par_lettre[index][mot_index];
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
    char derniere_lettre = 0;
    for (int i = 0; i < taille; i++) {
        if (combinaisons[i].lettre != derniere_lettre && derniere_lettre != 0) {
            printf("\n");
        }
        afficher_combinaison(combinaisons[i]);
        derniere_lettre = combinaisons[i].lettre;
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
            strcpy(combinaisons[index].mot, get_mot_aleatoire(lettres[i], j));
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

// Fonction pour chercher une combinaison
Combinaison* chercher_combinaison(Combinaison* combinaisons, int taille, char lettre, int couleur_id) {
    for (int i = 0; i < taille; i++) {
        if (combinaisons[i].lettre == lettre && combinaisons[i].couleur_id == couleur_id) {
            return &combinaisons[i];
        }
    }
    return NULL;
}

// Mode creation de phrase
void mode_phrase(Combinaison* combinaisons, int taille) {
    printf("%s%s=== CREER UNE PHRASE ===%s\n\n", BOLD, YELLOW, RESET);
    printf("Saisissez des combinaisons avec caracteres speciaux optionnels.\n");
    printf("Format: [caracteres] LETTRE COULEUR ... (appuyez sur ENTER pour terminer)\n");
    printf("Exemple: ! A 1  ? M 4  O 6\n");
    printf("Couleurs: 1=Rouge, 2=Vert, 3=Jaune, 4=Bleu, 5=Magenta, 6=Cyan, 7=Blanc\n\n");
    
    char phrase_lettres[2000] = "";
    char phrase_mots[2000] = "";
    int premier = 1;
    
    char buffer[1000];
    printf("Entrez la phrase (une ligne): ");
    fflush(stdout);
    
    if (fgets(buffer, sizeof(buffer), stdin) == NULL) {
        return;
    }
    
    // Parser la ligne saisie
    int i = 0;
    while (i < strlen(buffer)) {
        // Passer les espaces
        while (i < strlen(buffer) && (buffer[i] == ' ' || buffer[i] == '\t')) {
            i++;
        }
        
        if (i >= strlen(buffer) || buffer[i] == '\n') break;
        
        char caractere_special = 0;
        
        // Verifier si c'est un caractere special (pas lettre, pas chiffre, pas espace)
        if (buffer[i] != ' ' && buffer[i] != '\t' && buffer[i] != '\n' &&
            !(buffer[i] >= 'A' && buffer[i] <= 'Z') && 
            !(buffer[i] >= 'a' && buffer[i] <= 'z') && 
            !(buffer[i] >= '0' && buffer[i] <= '9')) {
            caractere_special = buffer[i];
            i++;
            // Passer les espaces apres le caractere special
            while (i < strlen(buffer) && (buffer[i] == ' ' || buffer[i] == '\t')) {
                i++;
            }
        }
        
        // Lire la lettre
        if (i >= strlen(buffer)) break;
        char lettre_input = buffer[i];
        i++;
        
        // Passer les espaces
        while (i < strlen(buffer) && (buffer[i] == ' ' || buffer[i] == '\t')) {
            i++;
        }
        
        // Lire le numero de couleur
        if (i >= strlen(buffer) || buffer[i] < '0' || buffer[i] > '9') {
            printf("%sFormate invalide!%s\n", RED, RESET);
            continue;
        }
        
        int couleur_input = buffer[i] - '0';
        i++;
        
        couleur_input--; // Convertir 1-7 en 0-6
        lettre_input = (lettre_input >= 'a' && lettre_input <= 'z') ? lettre_input - 32 : lettre_input;
        
        if (lettre_input < 'A' || lettre_input > 'Z' || couleur_input < 0 || couleur_input >= NB_COULEURS) {
            printf("%sCombinaison invalide!%s\n", RED, RESET);
            continue;
        }
        
        Combinaison* comb = chercher_combinaison(combinaisons, taille, lettre_input, couleur_input);
        
        if (comb != NULL) {
            if (!premier) {
                strcat(phrase_lettres, " ");
                strcat(phrase_mots, " ");
            }
            
            // Ajouter caractere special s'il existe (avec la couleur de la lettre)
            if (caractere_special != 0) {
                char char_str[2];
                char_str[0] = caractere_special;
                char_str[1] = '\0';
                strcat(phrase_lettres, comb->couleur_code);
                strcat(phrase_lettres, char_str);
                strcat(phrase_lettres, RESET);
                strcat(phrase_mots, comb->couleur_code);
                strcat(phrase_mots, char_str);
                strcat(phrase_mots, RESET);
            }
            
            // Ajouter la lettre coloree
            strcat(phrase_lettres, comb->couleur_code);
            char lettre_str[2];
            lettre_str[0] = comb->lettre;
            lettre_str[1] = '\0';
            strcat(phrase_lettres, lettre_str);
            strcat(phrase_lettres, RESET);
            
            // Ajouter le mot colore
            strcat(phrase_mots, comb->couleur_code);
            strcat(phrase_mots, comb->mot);
            strcat(phrase_mots, RESET);
            
            premier = 0;
        }
    }
    
    printf("\n\n%s%s=== PHRASE GENEREE ===%s\n\n", BOLD, CYAN, RESET);
    printf("%s%sLettres colorees:%s\n%s\n\n", BOLD, YELLOW, RESET, phrase_lettres);
    printf("%s%sMots associes:%s\n%s\n\n", BOLD, YELLOW, RESET, phrase_mots);
}

// Menu principal
void afficher_menu() {
    printf("%s%s========================================%s\n", BOLD, CYAN, RESET);
    printf("%s  LETTRE + COULEUR + MOT               %s\n", BOLD, CYAN);
    printf("%s========================================%s\n\n", BOLD, CYAN, RESET);
    printf("1. Afficher toutes les combinaisons\n");
    printf("2. Mode interactif (une par une)\n");
    printf("3. Rechercher par lettre\n");
    printf("4. Rechercher par couleur\n");
    printf("5. Creer une phrase\n");
    printf("6. Regenerer les mots aleatoires\n");
    printf("7. Quitter\n");
    printf("\nChoisissez une option (1-7): ");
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
                mode_phrase(combinaisons, taille);
                break;
            case 6:
                printf("%sRegeneration des mots aleatoires...%s\n", YELLOW, RESET);
                taille = generer_combinaisons(combinaisons);
                printf("%sFait!%s\n", GREEN, RESET);
                break;
            case 7:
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
