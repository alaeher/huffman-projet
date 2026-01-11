#include <stdio.h>   // Pour printf, fprintf
#include <stdlib.h>  // Pour malloc, exit
#include "bt.h"      // Inclut les définitions de Node et prototypes

// ============================================
// 1. CRÉATION D'UN NOUVEAU NŒUD
// ============================================
Node* createNode(unsigned char data, unsigned int frequency) {
    // Allouer dynamiquement la mémoire pour un nouveau nœud
    Node* newNode = (Node*)malloc(sizeof(Node));
    
    // Vérifier si l'allocation a réussi
    if (!newNode) {
        printf("Erreur d'allocation mémoire pour le nœud\n");
        exit(1);  // Quitte le programme en cas d'échec
    }
    
    // Initialiser les champs du nœud
    newNode->data = data;           // Caractère ou 0 pour nœud interne
    newNode->frequency = frequency; // Fréquence/poids du nœud
    newNode->left = NULL;           // Pas de fils gauche
    newNode->right = NULL;          // Pas de fils droit
    
    return newNode;  // Retourner le pointeur vers le nœud créé
}

// ============================================
// 2. INSERTION D'UN NŒUD DANS L'ARBRE
// ============================================
void insertNode(Node** root, Node* node) {
    // Cas de base : nœud à insérer est NULL
    if (!node) return;
    
    // Cas 1 : l'arbre est vide, le nœud devient la racine
    if (*root == NULL) {
        *root = node;
        return;
    }
    
    // Cas 2 : insertion selon la fréquence (ABR = Arbre Binaire de Recherche)
    // On insère à gauche si fréquence plus petite, à droite sinon
    if (node->frequency < (*root)->frequency) {
        // Récursion dans le sous-arbre gauche
        insertNode(&(*root)->left, node);
    } else {
        // Récursion dans le sous-arbre droit
        insertNode(&(*root)->right, node);
    }
}

// ============================================
// 3. LIBÉRATION DE LA MÉMOIRE DE L'ARBRE
// ============================================
void freeTree(Node* root) {
    // Cas de base : arbre vide
    if (!root) return;
    
    // Libération récursive post-ordre (gauche → droite → racine)
    freeTree(root->left);   // Libérer le sous-arbre gauche
    freeTree(root->right);  // Libérer le sous-arbre droit
    free(root);             // Libérer le nœud courant
}

// ============================================
// 4. AFFICHAGE DE L'ARBRE (ROTATION 90° GAUCHE)
// ============================================
void printTree(Node* root, int depth) {
    // Cas de base : arbre vide
    if (!root) return;
    
    // 1. Afficher d'abord le sous-arbre droit (en haut dans l'affichage)
    // Augmente la profondeur pour l'indentation
    printTree(root->right, depth + 1);
    
    // 2. Afficher l'indentation selon la profondeur
    // Chaque niveau = 4 espaces
    for (int i = 0; i < depth; i++) {
        printf("    ");  // 4 espaces par niveau
    }
    
    // 3. Afficher le nœud courant avec format adapté
    if (root->data == 0) {
        // Cas spécial : nœud interne (sans caractère)
        // Affiche uniquement la fréquence
        printf("[%u]\n", root->frequency);
    } else {
        // Nœud feuille avec caractère
        // Vérifie le type de caractère pour un affichage lisible
        if (root->data >= 32 && root->data <= 126) {
            // Caractère ASCII imprimable standard
            printf("[%c:%u]\n", root->data, root->frequency);
        } else if (root->data == 10) {
            // Caractère spécial : saut de ligne
            printf("[\\n:%u]\n", root->frequency);
        } else if (root->data == 13) {
            // Caractère spécial : retour chariot
            printf("[\\r:%u]\n", root->frequency);
        } else {
            // Caractère non-imprimable : affichage hexadécimal
            printf("[0x%02X:%u]\n", root->data, root->frequency);
        }
    }
    
    // 4. Afficher le sous-arbre gauche (en bas dans l'affichage)
    printTree(root->left, depth + 1);
}