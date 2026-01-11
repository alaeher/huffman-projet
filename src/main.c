#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "huffman.h"  // Inclut les déclarations des fonctions Huffman

int main() {
    int choix;                    // Variable pour le choix de l'utilisateur
    char input[100], output[100]; // Buffers pour les noms de fichiers
    
    // ============================================
    // BOUCLE PRINCIPALE DU MENU
    // ============================================
    do {
        // Affichage du menu
        printf("\n=== PROJET HUFFMAN ===\n");
        printf("1. Analyser un fichier\n");
        printf("2. Compresser un fichier\n");
        printf("3. Decompresser un fichier\n");
        printf("4. Quitter\n");
        printf("Choix: ");
        scanf("%d", &choix);      // Lecture du choix
        getchar();                // Consomme le '\n' restant dans le buffer
        
        // ============================================
        // TRAITEMENT DES CHOIX
        // ============================================
        switch(choix) {
            // ====================
            // CAS 1 : ANALYSE
            // ====================
            case 1:
                printf("Fichier a analyser: ");
                fgets(input, sizeof(input), stdin);  // Lecture sûre avec limite
                input[strcspn(input, "\n")] = '\0';  // Supprime le '\n' final
                
                int size;  // Taille de la table de fréquences
                // Analyse du fichier
                FrequencyTable* table = analyzeFile(input, &size);
                
                if (table) {  // Vérifie que l'analyse a réussi
                    // 1. Affiche la table des fréquences
                    printAnalysis(table, size);
                    
                    // 2. Construit et affiche l'arbre de Huffman
                    Node* tree = buildHuffmanTree(table, size);
                    printf("\n=== ARBRE HUFFMAN ===\n");
                    printTree(tree, 0);  // Affichage avec profondeur 0
                    
                    // 3. Génère et affiche les codes Huffman
                    HuffmanCode codes[256];  // Tableau pour les codes
                    int codeCount = 0;       // Compteur de codes
                    char temp[256] = {0};    // Buffer temporaire pour construction
                    generateHuffmanCodes(tree, temp, 0, codes, &codeCount);
                    printHuffmanCodes(codes, codeCount);
                    
                    // 4. Nettoyage de la mémoire
                    free(table);   // Libère la table des fréquences
                    freeTree(tree); // Libère récursivement l'arbre
                }
                break;
                
            // ====================
            // CAS 2 : COMPRESSION
            // ====================
            case 2:
                printf("Fichier source: ");
                fgets(input, sizeof(input), stdin);
                input[strcspn(input, "\n")] = '\0';
                
                printf("Fichier compresse: ");
                fgets(output, sizeof(output), stdin);
                output[strcspn(output, "\n")] = '\0';
                
                // Appel de la fonction de compression
                compressFile(input, output);
                break;
                
            // ====================
            // CAS 3 : DÉCOMPRESSION
            // ====================
            case 3:
                printf("Fichier compresse: ");
                fgets(input, sizeof(input), stdin);
                input[strcspn(input, "\n")] = '\0';
                
                printf("Fichier decompresse: ");
                fgets(output, sizeof(output), stdin);
                output[strcspn(output, "\n")] = '\0';
                
                // Appel de la fonction de décompression
                decompressFile(input, output);
                break;
                
            // ====================
            // CAS 4 : QUITTER
            // ====================
            case 4:
                printf("Au revoir!\n");
                break;
                
            // ====================
            // CAS PAR DÉFAUT
            // ====================
            default:
                printf("Choix invalide.\n");
        }
    } while (choix != 4);  // Continue jusqu'à ce que l'utilisateur choisisse 4
    
    return 0;  // Fin normale du programme
}