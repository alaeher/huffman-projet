#ifndef HUFFMAN_H            // Empêche l’inclusion multiple du fichier d’en-tête
#define HUFFMAN_H            // Définit le symbole HUFFMAN_H

#include "bt.h"              // Inclut la définition de l’arbre binaire (Node)

#define MAX_CODE_LEN 256     // Définit la longueur maximale d’un code Huffman

/* Structure pour stocker un code Huffman */
typedef struct {

    unsigned char character; // Stocke le caractère original (ASCII)

    char code[MAX_CODE_LEN]; // Stocke le code binaire associé (ex: "0101")

} HuffmanCode;               // Alias du type struct HuffmanCode

/* Structure pour la table de fréquences */
typedef struct {

    unsigned char character; // Stocke un caractère ASCII

    int frequency;           // Stocke le nombre de fois où le caractère apparaît

} FrequencyTable;            // Alias du type struct FrequencyTable

/* Prototypes des fonctions principales */

FrequencyTable* analyzeFile(const char* filename, int* size);
// Analyse le fichier et retourne la table de fréquences des caractères

void printAnalysis(FrequencyTable* table, int size);
// Affiche la table de fréquences à l’écran

Node* buildHuffmanTree(FrequencyTable* table, int size);
// Construit l’arbre de Huffman à partir de la table de fréquences

void generateHuffmanCodes(Node* root, char* code, int depth, 
                         HuffmanCode* codes, int* index);
// Génère les codes Huffman en parcourant l’arbre (0 à gauche, 1 à droite)

void printHuffmanCodes(HuffmanCode* codes, int size);
// Affiche tous les codes Huffman générés

void compressFile(const char* inputFile, const char* outputFile);
// Compresse un fichier en utilisant l’algorithme de Huffman

void decompressFile(const char* inputFile, const char* outputFile);
// Décompresse un fichier compressé avec Huffman

#endif                       // Fin de la protection contre les inclusions multiples
