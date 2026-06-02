#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""
Programme pour associer des combinaisons LETTRE + COULEUR à des mots
Affichage coloré dans le terminal
"""

import os
import sys
from random import choice, shuffle

# Code ANSI pour les couleurs
RESET = "\033[0m"
BOLD = "\033[1m"
RED = "\033[31m"
GREEN = "\033[32m"
YELLOW = "\033[33m"
BLUE = "\033[34m"
MAGENTA = "\033[35m"
CYAN = "\033[36m"
WHITE = "\033[37m"

COULEURS = {
    0: {"nom": "Rouge", "code": RED},
    1: {"nom": "Vert", "code": GREEN},
    2: {"nom": "Jaune", "code": YELLOW},
    3: {"nom": "Bleu", "code": BLUE},
    4: {"nom": "Magenta", "code": MAGENTA},
    5: {"nom": "Cyan", "code": CYAN},
    6: {"nom": "Blanc", "code": WHITE}
}

MOTS_EXEMPLE = [
    "Amour", "Beauté", "Courage", "Danse", "Étoile",
    "Feu", "Grâce", "Harmonie", "Inspiration", "Joie",
    "Kaléidoscope", "Liberté", "Musique", "Nature", "Onde",
    "Poésie", "Quête", "Rêve", "Soleil", "Transformation",
    "Univers", "Vague", "Whisper", "eXpression", "Zénitude",
    "Aurore", "Brise", "Couleur", "Douceur", "Écho",
    "Fluide", "Géométrie", "Horizon", "Illusion", "Jeu"
]

class Combinaison:
    def __init__(self, lettre, couleur_id, couleur_nom, couleur_code, mot):
        self.lettre = lettre
        self.couleur_id = couleur_id
        self.couleur_nom = couleur_nom
        self.couleur_code = couleur_code
        self.mot = mot
    
    def afficher(self):
        """Affiche la combinaison avec couleurs"""
        print(f"{self.couleur_code}{BOLD}{self.lettre} {self.couleur_nom}{RESET} - {self.couleur_code}{self.mot}{RESET}")

def generer_combinaisons():
    """Génère toutes les combinaisons LETTRE + COULEUR"""
    combinaisons = []
    lettres = "ABCDEFGHIJKLMNOPQRSTUVWXYZ"
    
    for lettre in lettres:
        for couleur_id, couleur_info in COULEURS.items():
            mot = choice(MOTS_EXEMPLE)
            comb = Combinaison(
                lettre, 
                couleur_id, 
                couleur_info["nom"], 
                couleur_info["code"], 
                mot
            )
            combinaisons.append(comb)
    
    return combinaisons

def afficher_tableau(combinaisons):
    """Affiche un tableau de toutes les combinaisons"""
    print(f"\n{BOLD}{CYAN}=== COMBINAISONS LETTRE + COULEUR ==={RESET}\n")
    for comb in combinaisons:
        comb.afficher()
    print()

def mode_interactif(combinaisons):
    """Mode interactif : affiche les combinaisons une par une"""
    print(f"{BOLD}{YELLOW}=== MODE INTERACTIF ==={RESET}")
    print("Appuyez sur ENTER pour afficher chaque combinaison...\n")
    
    for i, comb in enumerate(combinaisons, 1):
        print(f"{BOLD}[{i}/{len(combinaisons)}]{RESET} ", end="")
        comb.afficher()
        input()

def mode_recherche_lettre(combinaisons):
    """Recherche par lettre"""
    print(f"{BOLD}{GREEN}=== RECHERCHE PAR LETTRE ==={RESET}")
    lettre = input("Quelle lettre cherchez-vous? (A-Z): ").upper()
    
    resultats = [c for c in combinaisons if c.lettre == lettre]
    
    if not resultats:
        print(f"{RED}Aucune combinaison trouvée!{RESET}\n")
    else:
        print(f"\n{BOLD}Combinaisons pour la lettre {lettre}:{RESET}\n")
        for comb in resultats:
            comb.afficher()
        print(f"{BOLD}{CYAN}Trouvé: {len(resultats)} combinaison(s){RESET}\n")

def mode_recherche_couleur(combinaisons):
    """Recherche par couleur"""
    print(f"{BOLD}{MAGENTA}=== RECHERCHE PAR COULEUR ==={RESET}\n")
    print("Couleurs disponibles:")
    for id_couleur, couleur_info in COULEURS.items():
        print(f"  {id_couleur + 1}. {couleur_info['nom']}")
    
    try:
        choix = int(input(f"Choisissez (1-{len(COULEURS)}): ")) - 1
        
        if choix < 0 or choix >= len(COULEURS):
            print(f"{RED}Choix invalide!{RESET}\n")
            return
        
        resultats = [c for c in combinaisons if c.couleur_id == choix]
        couleur_nom = COULEURS[choix]["nom"]
        
        print(f"\n{BOLD}Combinaisons de couleur {couleur_nom}:{RESET}\n")
        for comb in resultats:
            comb.afficher()
        print()
    
    except ValueError:
        print(f"{RED}Entrée invalide!{RESET}\n")

def mode_grille(combinaisons):
    """Affiche une grille interactive par lettre"""
    print(f"{BOLD}{YELLOW}=== MODE GRILLE ==={RESET}\n")
    lettres = sorted(set(c.lettre for c in combinaisons))
    
    print("Lettres disponibles:")
    for i, lettre in enumerate(lettres, 1):
        print(f"  {i:2d}. {lettre}", end="  ")
        if i % 8 == 0:
            print()
    print("\n")
    
    try:
        choix = int(input("Choisissez une lettre (numéro): ")) - 1
        
        if choix < 0 or choix >= len(lettres):
            print(f"{RED}Choix invalide!{RESET}\n")
            return
        
        lettre_selectionnee = lettres[choix]
        resultats = [c for c in combinaisons if c.lettre == lettre_selectionnee]
        
        print(f"\n{BOLD}{CYAN}Grille pour la lettre {lettre_selectionnee}:{RESET}\n")
        
        # Affiche les couleurs en grille
        for comb in resultats:
            comb.afficher()
        print()
    
    except ValueError:
        print(f"{RED}Entrée invalide!{RESET}\n")

def afficher_menu():
    """Affiche le menu principal"""
    print(f"\n{BOLD}{CYAN}╔════════════════════════════════════════╗{RESET}")
    print(f"{BOLD}{CYAN}║  LETTRE + COULEUR + MOT               ║{RESET}")
    print(f"{BOLD}{CYAN}╚════════════════════════════════════════╝{RESET}\n")
    print("1. Afficher toutes les combinaisons")
    print("2. Mode interactif (une par une)")
    print("3. Rechercher par lettre")
    print("4. Rechercher par couleur")
    print("5. Mode grille (par lettre)")
    print("6. Régénérer les mots aléatoires")
    print("7. Quitter")
    print("\nChoisissez une option (1-7): ", end="")

def main():
    """Fonction principale"""
    os.system('cls' if os.name == 'nt' else 'clear')
    
    combinaisons = generer_combinaisons()
    
    while True:
        afficher_menu()
        
        try:
            choix = input().strip()
            
            if choix == "1":
                os.system('cls' if os.name == 'nt' else 'clear')
                afficher_tableau(combinaisons)
            
            elif choix == "2":
                os.system('cls' if os.name == 'nt' else 'clear')
                mode_interactif(combinaisons)
            
            elif choix == "3":
                os.system('cls' if os.name == 'nt' else 'clear')
                mode_recherche_lettre(combinaisons)
            
            elif choix == "4":
                os.system('cls' if os.name == 'nt' else 'clear')
                mode_recherche_couleur(combinaisons)
            
            elif choix == "5":
                os.system('cls' if os.name == 'nt' else 'clear')
                mode_grille(combinaisons)
            
            elif choix == "6":
                os.system('cls' if os.name == 'nt' else 'clear')
                print(f"{YELLOW}Régénération des mots aléatoires...{RESET}")
                combinaisons = generer_combinaisons()
                print(f"{GREEN}Fait!{RESET}\n")
            
            elif choix == "7":
                print(f"{CYAN}Au revoir!{RESET}\n")
                break
            
            else:
                os.system('cls' if os.name == 'nt' else 'clear')
                print(f"{RED}Option invalide! Veuillez choisir 1-7.{RESET}\n")
        
        except KeyboardInterrupt:
            print(f"\n{CYAN}Program interrompu.{RESET}\n")
            break
        except Exception as e:
            print(f"{RED}Erreur: {e}{RESET}\n")

if __name__ == "__main__":
    main()
