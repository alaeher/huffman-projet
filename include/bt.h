#ifndef BT_H              // Empêche l'inclusion multiple du fichier d’en-tête
#define BT_H              // Définit le symbole BT_H

/* Structure représentant un nœud d'arbre binaire */
typedef struct Node {     

    unsigned char data;   // Stocke un caractère (0 si c’est un nœud interne)
    
    unsigned int frequency; // Stocke le nombre d’occurrences du caractère
    
    struct Node* left;    // Pointeur vers le fils gauche (représente le bit 0)
    
    struct Node* right;   // Pointeur vers le fils droit (représente le bit 1)

} Node;                  // Alias du type "struct Node"

/* Prototypes des fonctions de gestion d'arbre */

Node* createNode(unsigned char data, unsigned int frequency);
// Crée un nouveau nœud avec un caractère et sa fréquence

void insertNode(Node** root, Node* node);
// Insère un nœud dans l’arbre binaire en respectant une règle donnée

void freeTree(Node* root);
// Libère la mémoire de tous les nœuds de l’arbre

void printTree(Node* root, int depth);
// Affiche l’arbre de façon hiérarchique (profondeur utilisée pour l'indentation)

#endif                    // Fin de la protection contre les inclusions multiples
