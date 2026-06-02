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

#define FICHIER_COMBINAISONS "combinaisons.dat"
#define FICHIER_PHRASES "phrases.txt"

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
    {"Inspiration", "Illusion", "Innocence", "Ideale", "Instinct", "Illumination", "Image", "Inevitable", "Integrite", "Ironie"},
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
    {"Quete", "Quiescence", "Quartz", "Quarte", "Quotidien", "Qualite", "Quietude", "Quereleur", "Question", "Quisqualis"},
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

void afficher_ascii_art() {
    printf("%s%s", BOLD, CYAN);
    printf("  __                                                   \n");
    printf(" /              /                                      \n");
    printf("(     ___      (  ___       ___                        \n");
    printf("|   )|   )|   )| |___)|   )|   )                       \n");
    printf("|__/ |__/ |__/ | |__  |__/ |                           \n");
    printf("                                                       \n");
    printf("                                                       \n");
    printf("    |                /         /    /                  \n");
    printf(" ___| ___  ___      (     ___ (___ (___  ___  ___  ___ \n");
    printf("|   )|___)|___      |   )|___)|    |    |   )|___)|___ \n");
    printf("|__/ |__   __/      |__/ |__  |__  |__  |    |__   __/ \n");
    printf("%s\n", RESET);
}

// Sauvegarde les combinaisons dans un fichier binaire
int sauvegarder_combinaisons(Combinaison* combinaisons, int taille) {
    FILE* f = fopen(FICHIER_COMBINAISONS, "wb");
    if (f == NULL) return 0;
    fwrite(&taille, sizeof(int), 1, f);
    fwrite(combinaisons, sizeof(Combinaison), taille, f);
    fclose(f);
    return 1;
}

// Charge les combinaisons depuis le fichier, retourne le nombre chargé ou 0 si échec
int charger_combinaisons(Combinaison* combinaisons) {
    FILE* f = fopen(FICHIER_COMBINAISONS, "rb");
    if (f == NULL) return 0;
    int taille = 0;
    if (fread(&taille, sizeof(int), 1, f) != 1 || taille != 26 * NB_COULEURS) {
        fclose(f);
        return 0;
    }
    if ((int)fread(combinaisons, sizeof(Combinaison), taille, f) != taille) {
        fclose(f);
        return 0;
    }
    fclose(f);
    return taille;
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
    printf("%s", RESET);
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
        // Melange Fisher-Yates sur les indices de mots pour garantir l'unicite
        int indices[MOTS_PAR_LETTRE];
        for (int k = 0; k < MOTS_PAR_LETTRE; k++) indices[k] = k;
        for (int k = MOTS_PAR_LETTRE - 1; k > 0; k--) {
            int r = rand() % (k + 1);
            int tmp = indices[k]; indices[k] = indices[r]; indices[r] = tmp;
        }

        for (int j = 0; j < NB_COULEURS; j++) {
            combinaisons[index].lettre = lettres[i];
            combinaisons[index].couleur_id = j;
            strcpy(combinaisons[index].couleur_nom, couleurs_noms[j]);
            strcpy(combinaisons[index].couleur_code, couleurs_codes[j]);
            strcpy(combinaisons[index].mot, mots_par_lettre[i][indices[j]]);
            index++;
        }
    }
    return index;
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
        printf("%sAucune combinaison trouvee!%s\n", RED, RESET);
    } else {
        printf("%s%sTrouve: %d combinaison(s)%s\n", BOLD, CYAN, trouve, RESET);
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

// Sauvegarde une phrase (texte brut) dans le fichier des phrases
void sauvegarder_phrase(const char* lettres_plain, const char* mots_plain) {
    FILE* f = fopen(FICHIER_PHRASES, "a");
    if (f == NULL) {
        printf("%sImpossible d'ouvrir %s pour ecriture.%s\n", RED, FICHIER_PHRASES, RESET);
        return;
    }
    time_t t = time(NULL);
    struct tm* tm_info = localtime(&t);
    char horodatage[20];
    strftime(horodatage, sizeof(horodatage), "%Y-%m-%d %H:%M:%S", tm_info);

    fprintf(f, "[%s]\n", horodatage);
    fprintf(f, "Lettres : %s\n", lettres_plain);
    fprintf(f, "Mots    : %s\n\n", mots_plain);
    fclose(f);
    printf("%sSauvegarde dans %s%s\n", GREEN, FICHIER_PHRASES, RESET);
}

// Mode creation de phrase
void mode_phrase(Combinaison* combinaisons, int taille) {
    printf("%s%s=== CREER UNE PHRASE ===%s\n\n", BOLD, YELLOW, RESET);
    printf("Saisissez des combinaisons avec caracteres speciaux optionnels.\n");
    printf("Format: [caractere_special] LETTRE COULEUR ...\n");
    printf("Exemple: ! A 1  ? M 4  O 6\n");
    printf("Couleurs: 1=Rouge, 2=Vert, 3=Jaune, 4=Bleu, 5=Magenta, 6=Cyan, 7=Blanc\n\n");

    char phrase_lettres[4096] = "";
    char phrase_mots[4096] = "";
    char phrase_lettres_plain[1024] = "";
    char phrase_mots_plain[1024] = "";
    int premier = 1;

    char buffer[1000];
    printf("Entrez la phrase (une ligne): ");
    fflush(stdout);

    if (fgets(buffer, sizeof(buffer), stdin) == NULL) {
        return;
    }

    // Parser la ligne saisie
    int i = 0;
    int buf_len = (int)strlen(buffer);
    while (i < buf_len) {
        // Passer les espaces
        while (i < buf_len && (buffer[i] == ' ' || buffer[i] == '\t')) {
            i++;
        }

        if (i >= buf_len || buffer[i] == '\n') break;

        char caractere_special = 0;

        // Verifier si c'est un caractere special (pas lettre, pas chiffre, pas espace)
        if (buffer[i] != ' ' && buffer[i] != '\t' && buffer[i] != '\n' &&
            !(buffer[i] >= 'A' && buffer[i] <= 'Z') &&
            !(buffer[i] >= 'a' && buffer[i] <= 'z') &&
            !(buffer[i] >= '0' && buffer[i] <= '9')) {
            caractere_special = buffer[i];
            i++;
            // Passer les espaces apres le caractere special
            while (i < buf_len && (buffer[i] == ' ' || buffer[i] == '\t')) {
                i++;
            }
        }

        // Lire la lettre
        if (i >= buf_len) break;
        char lettre_input = buffer[i];
        i++;

        // Passer les espaces
        while (i < buf_len && (buffer[i] == ' ' || buffer[i] == '\t')) {
            i++;
        }

        // Lire le numero de couleur
        if (i >= buf_len || buffer[i] < '0' || buffer[i] > '9') {
            printf("%sFormat invalide!%s\n", RED, RESET);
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
                strcat(phrase_lettres_plain, " ");
                strcat(phrase_mots_plain, " ");
            }

            char char_str[2] = {0, 0};

            // Ajouter caractere special s'il existe
            if (caractere_special != 0) {
                char_str[0] = caractere_special;
                strcat(phrase_lettres, comb->couleur_code);
                strcat(phrase_lettres, char_str);
                strcat(phrase_lettres, RESET);
                strcat(phrase_mots, comb->couleur_code);
                strcat(phrase_mots, char_str);
                strcat(phrase_mots, RESET);
                strcat(phrase_lettres_plain, char_str);
                strcat(phrase_mots_plain, char_str);
            }

            // Ajouter la lettre coloree
            char lettre_str[2] = {comb->lettre, '\0'};
            strcat(phrase_lettres, comb->couleur_code);
            strcat(phrase_lettres, lettre_str);
            strcat(phrase_lettres, RESET);
            strcat(phrase_lettres_plain, lettre_str);

            // Ajouter le mot colore
            strcat(phrase_mots, comb->couleur_code);
            strcat(phrase_mots, comb->mot);
            strcat(phrase_mots, RESET);
            strcat(phrase_mots_plain, comb->mot);

            premier = 0;
        }
    }

    printf("\n\n%s%s=== PHRASE GENEREE ===%s\n\n", BOLD, CYAN, RESET);
    printf("%s%sLettres colorees:%s\n%s\n\n", BOLD, YELLOW, RESET, phrase_lettres);
    printf("%s%sMots associes:%s\n%s\n\n", BOLD, YELLOW, RESET, phrase_mots);

    if (premier) return; // rien n'a ete genere

    printf("Sauvegarder cette phrase dans %s? (o/n): ", FICHIER_PHRASES);
    char rep;
    scanf("%c", &rep);
    if (rep == 'o' || rep == 'O') {
        sauvegarder_phrase(phrase_lettres_plain, phrase_mots_plain);
    }
}

// Menu principal
void afficher_menu() {
    printf("%s%s========================================%s\n", BOLD, CYAN, RESET);
    printf("%s%s  LETTRE + COULEUR + MOT               %s\n", BOLD, CYAN, RESET);
    printf("%s%s========================================%s\n\n", BOLD, CYAN, RESET);
    printf("1. Afficher toutes les combinaisons\n");
    printf("2. Rechercher par lettre\n");
    printf("3. Rechercher par couleur\n");
    printf("4. Creer une phrase\n");
    printf("5. Regenerer les mots aleatoires\n");
    printf("6. Quitter\n");
    printf("\nChoisissez une option (1-6): ");
}

int main() {
    srand(time(NULL));

    afficher_ascii_art();

    // Allocation de la memoire pour les combinaisons
    Combinaison* combinaisons = (Combinaison*)malloc(26 * NB_COULEURS * sizeof(Combinaison));

    if (combinaisons == NULL) {
        printf("%sErreur d'allocation memoire!%s\n", RED, RESET);
        return 1;
    }

    // Charger les combinaisons sauvegardees, ou en generer de nouvelles
    int taille = charger_combinaisons(combinaisons);
    if (taille == 0) {
        printf("%sAucune sauvegarde trouvee, generation de nouvelles combinaisons...%s\n", YELLOW, RESET);
        taille = generer_combinaisons(combinaisons);
        if (!sauvegarder_combinaisons(combinaisons, taille)) {
            printf("%sImpossible de sauvegarder les combinaisons.%s\n", RED, RESET);
        }
    } else {
        printf("%sCombinaisons chargees depuis %s%s\n", GREEN, FICHIER_COMBINAISONS, RESET);
    }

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
                mode_recherche(combinaisons, taille);
                break;
            case 3:
                mode_couleur(combinaisons, taille);
                break;
            case 4:
                mode_phrase(combinaisons, taille);
                break;
            case 5:
                printf("%sRegeneration des mots aleatoires...%s\n", YELLOW, RESET);
                taille = generer_combinaisons(combinaisons);
                if (sauvegarder_combinaisons(combinaisons, taille)) {
                    printf("%sFait! Combinaisons sauvegardees.%s\n", GREEN, RESET);
                } else {
                    printf("%sFait! (sauvegarde echouee)%s\n", YELLOW, RESET);
                }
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
