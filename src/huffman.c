#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "huffman.h"

// ==================== FONCTIONS D'ANALYSE ====================

// Analyse un fichier et compte la fréquence de chaque caractère
FrequencyTable* analyzeFile(const char* filename, int* size) {
    // 1. Ouvrir le fichier en mode binaire
    FILE* file = fopen(filename, "rb");
    if (!file) {
        printf("Erreur: impossible d'ouvrir %s\n", filename);
        return NULL;
    }
    
    // 2. Tableau pour compter les fréquences (256 caractères ASCII étendu)
    int freq[256] = {0};  // Initialisation à zéro
    unsigned char ch;
    int total = 0;  // Compteur total de caractères
    
    // 3. Lire le fichier caractère par caractère
    while (fread(&ch, 1, 1, file) == 1) {
        freq[ch]++;    // Incrémente le compteur pour ce caractère
        total++;       // Incrémente le total
    }
    fclose(file);
    
    // 4. Compter combien de caractères différents sont présents
    int unique = 0;
    for (int i = 0; i < 256; i++) {
        if (freq[i] > 0) unique++;  // Caractère présent au moins une fois
    }
    
    // 5. Allouer un tableau pour stocker les paires (caractère, fréquence)
    FrequencyTable* table = malloc(unique * sizeof(FrequencyTable));
    if (!table) {
        printf("Erreur d'allocation mémoire\n");
        return NULL;
    }
    
    // 6. Remplir le tableau avec les caractères présents
    int idx = 0;
    for (int i = 0; i < 256; i++) {
        if (freq[i] > 0) {
            table[idx].character = (unsigned char)i;
            table[idx].frequency = freq[i];
            idx++;
        }
    }
    
    *size = unique;  // Retourner la taille via le pointeur
    return table;
}

// Affiche le tableau des fréquences de manière formatée
void printAnalysis(FrequencyTable* table, int size) {
    printf("\n=== TABLE DE FREQUENCES ===\n");
    printf("Car | Hex | Freq\n");
    printf("----|-----|-----\n");
    
    for (int i = 0; i < size; i++) {
        // Affichage formaté selon le type de caractère
        if (table[i].character >= 32 && table[i].character <= 126) {
            printf(" '%c' | 0x%02X | %d\n", 
                   table[i].character, table[i].character, table[i].frequency);
        } else if (table[i].character == 10) {  // Saut de ligne
            printf(" \\n  | 0x%02X | %d\n", table[i].character, table[i].frequency);
        } else if (table[i].character == 13) {  // Retour chariot
            printf(" \\r  | 0x%02X | %d\n", table[i].character, table[i].frequency);
        } else {  // Caractère non imprimable
            printf(" 0x%02X | 0x%02X | %d\n", 
                   table[i].character, table[i].character, table[i].frequency);
        }
    }
}

// ==================== ARBRE HUFFMAN ====================

// Construit l'arbre de Huffman à partir de la table de fréquences
Node* buildHuffmanTree(FrequencyTable* table, int size) {
    // Cas particuliers
    if (size == 0) return NULL;
    if (size == 1) {  // Un seul caractère : arbre dégénéré
        return createNode(table[0].character, table[0].frequency);
    }
    
    // 1. Créer un tableau de feuilles (nœuds terminaux)
    Node** nodes = malloc(size * sizeof(Node*));
    for (int i = 0; i < size; i++) {
        nodes[i] = createNode(table[i].character, table[i].frequency);
    }
    
    int remaining = size;  // Nombre de nœuds restants à traiter
    
    // 2. Algorithme de construction de Huffman
    while (remaining > 1) {
        // Trouver les deux nœuds de plus basse fréquence
        int min1 = 0, min2 = 1;
        
        // Initialiser min1 et min2 dans le bon ordre
        if (nodes[min1]->frequency > nodes[min2]->frequency) {
            int temp = min1;
            min1 = min2;
            min2 = temp;
        }
        
        // Recherche linéaire pour trouver les deux minimums
        for (int i = 2; i < remaining; i++) {
            if (nodes[i]->frequency < nodes[min1]->frequency) {
                min2 = min1;
                min1 = i;
            } else if (nodes[i]->frequency < nodes[min2]->frequency) {
                min2 = i;
            }
        }
        
        // 3. Créer un nouveau nœud parent
        Node* parent = createNode(0, nodes[min1]->frequency + nodes[min2]->frequency);
        parent->left = nodes[min1];
        parent->right = nodes[min2];
        
        // 4. Remplacer min1 par le nouveau nœud
        nodes[min1] = parent;
        
        // 5. Déplacer le dernier nœud à la position min2
        if (min2 != remaining - 1) {
            nodes[min2] = nodes[remaining - 1];
        }
        
        remaining--;  // Un nœud de moins à traiter
    }
    
    Node* root = nodes[0];  // Le dernier nœud est la racine
    free(nodes);  // Libérer le tableau temporaire
    return root;
}

// Génère récursivement les codes Huffman à partir de l'arbre
void generateHuffmanCodes(Node* root, char* code, int depth, HuffmanCode* codes, int* index) {
    if (!root) return;
    
    // Feuille atteinte : stocker le code
    if (!root->left && !root->right) {
        codes[*index].character = root->data;
        code[depth] = '\0';  // Terminer la chaîne
        strcpy(codes[*index].code, code);
        (*index)++;
        return;
    }
    
    // Parcours récursif : 0 pour gauche, 1 pour droite
    if (root->left) {
        code[depth] = '0';
        generateHuffmanCodes(root->left, code, depth + 1, codes, index);
    }
    
    if (root->right) {
        code[depth] = '1';
        generateHuffmanCodes(root->right, code, depth + 1, codes, index);
    }
}

// Affiche les codes Huffman générés
void printHuffmanCodes(HuffmanCode* codes, int size) {
    printf("\n=== CODES HUFFMAN ===\n");
    printf("Car | Code\n");
    printf("----|-----\n");
    
    for (int i = 0; i < size; i++) {
        // Affichage formaté selon le type de caractère
        if (codes[i].character >= 32 && codes[i].character <= 126) {
            printf(" '%c' | %s\n", codes[i].character, codes[i].code);
        } else if (codes[i].character == 10) {
            printf(" \\n  | %s\n", codes[i].code);
        } else if (codes[i].character == 13) {
            printf(" \\r  | %s\n", codes[i].character, codes[i].code);
        } else {
            printf("0x%02X | %s\n", codes[i].character, codes[i].code);
        }
    }
}

// ==================== COMPRESSION OPTIMISÉE ====================

void compressFile(const char* inputFile, const char* outputFile) {
    printf("\n=== COMPRESSION DE %s ===\n", inputFile);
    
    // ÉTAPE 1 : Analyse des fréquences
    int tableSize;
    FrequencyTable* table = analyzeFile(inputFile, &tableSize);
    
    if (!table || tableSize == 0) {
        printf("Fichier vide ou erreur\n");
        return;
    }
    
    printAnalysis(table, tableSize);
    
    // ÉTAPE 2 : Construction de l'arbre de Huffman
    Node* tree = buildHuffmanTree(table, tableSize);
    
    printf("\n=== ARBRE HUFFMAN ===\n");
    printTree(tree, 0);
    
    // ÉTAPE 3 : Génération des codes
    HuffmanCode codes[256];
    int codeCount = 0;
    char tempCode[256] = {0};
    
    generateHuffmanCodes(tree, tempCode, 0, codes, &codeCount);
    printHuffmanCodes(codes, codeCount);
    
    // ÉTAPE 4 : Préparation des fichiers
    FILE* in = fopen(inputFile, "rb");
    FILE* out = fopen(outputFile, "wb");
    
    if (!in || !out) {
        printf("Erreur d'ouverture des fichiers\n");
        free(table);
        freeTree(tree);
        return;
    }
    
    // ÉTAPE 5 : Écriture de l'en-tête
    // Format : [nombre_codes] + [caractère + longueur_code + code_binaire]
    unsigned char headerCodeCount = (unsigned char)codeCount;
    fwrite(&headerCodeCount, 1, 1, out);
    
    for (int i = 0; i < codeCount; i++) {
        // Écrire le caractère
        fwrite(&codes[i].character, 1, 1, out);
        
        // Écrire la longueur du code
        unsigned char codeLen = (unsigned char)strlen(codes[i].code);
        fwrite(&codeLen, 1, 1, out);
        
        // Convertir le code texte en bits et l'écrire
        unsigned char codeByte = 0;
        int bitPos = 7;  // On remplit de gauche à droite
        
        for (int j = 0; j < codeLen; j++) {
            if (codes[i].code[j] == '1') {
                codeByte |= (1 << bitPos);
            }
            
            bitPos--;
            if (bitPos < 0 || j == codeLen - 1) {
                fwrite(&codeByte, 1, 1, out);
                codeByte = 0;
                bitPos = 7;
            }
        }
    }
    
    // ÉTAPE 6 : Création d'une table de recherche rapide
    char* codeLookup[256] = {NULL};
    for (int i = 0; i < codeCount; i++) {
        codeLookup[codes[i].character] = codes[i].code;
    }
    
    // ÉTAPE 7 : Compression des données
    unsigned char writeBuffer = 0;  // Buffer d'écriture
    int bitCount = 0;               // Nombre de bits dans le buffer
    unsigned char ch;               // Caractère lu
    
    while (fread(&ch, 1, 1, in) == 1) {
        char* huffCode = codeLookup[ch];
        if (huffCode) {
            // Ajouter chaque bit du code au buffer
            for (int i = 0; huffCode[i] != '\0'; i++) {
                writeBuffer = (writeBuffer << 1) | (huffCode[i] - '0');
                bitCount++;
                
                // Buffer plein : écrire l'octet
                if (bitCount == 8) {
                    fwrite(&writeBuffer, 1, 1, out);
                    writeBuffer = 0;
                    bitCount = 0;
                }
            }
        }
    }
    
    // ÉTAPE 8 : Écrire les bits restants et le padding
    if (bitCount > 0) {
        writeBuffer <<= (8 - bitCount);  // Aligner à gauche
        fwrite(&writeBuffer, 1, 1, out);
        fwrite(&bitCount, 1, 1, out);    // Stocker le nombre de bits valides
    } else {
        unsigned char fullByte = 8;      // Cas où tout était aligné
        fwrite(&fullByte, 1, 1, out);
    }
    
    fclose(in);
    fclose(out);
    
    // ÉTAPE 9 : Calcul des statistiques
    long originalSize, compressedSize;
    in = fopen(inputFile, "rb");
    out = fopen(outputFile, "rb");
    
    if (in && out) {
        fseek(in, 0, SEEK_END);
        fseek(out, 0, SEEK_END);
        originalSize = ftell(in);
        compressedSize = ftell(out);
        fclose(in);
        fclose(out);
        
        printf("\n=== STATISTIQUES ===\n");
        printf("Taille originale  : %ld octets\n", originalSize);
        printf("Taille compressee : %ld octets\n", compressedSize);
        
        if (originalSize > 0) {
            double ratio = (double)compressedSize / originalSize * 100;
            printf("Taux de compression : %.2f%%\n", ratio);
            
            if (ratio < 100) {
                printf("Espace gagne : %.2f%%\n", 100 - ratio);
            } else {
                printf("(Fichier plus grand pour petits textes)\n");
            }
        }
    }
    
    // Nettoyage
    free(table);
    freeTree(tree);
    printf("\n✅ Fichier compresse : %s\n", outputFile);
}

// ==================== DÉCOMPRESSION FINALE CORRIGÉE ====================

void decompressFile(const char* inputFile, const char* outputFile) {
    printf("\n=== DECOMPRESSION DE %s ===\n", inputFile);
    
    // 1. Ouvrir le fichier compressé
    FILE* in = fopen(inputFile, "rb");
    if (!in) {
        printf("Erreur: impossible d'ouvrir %s\n", inputFile);
        return;
    }
    
    // 2. Lire le nombre de codes
    unsigned char codeCount;
    if (fread(&codeCount, 1, 1, in) != 1) {
        printf("Erreur lecture nombre de codes\n");
        fclose(in);
        return;
    }
    
    printf("Nombre de codes: %d\n", codeCount);
    
    // 3. Lire tous les codes de l'en-tête
    HuffmanCode codes[256];
    long headerSize = 1; // Commence avec l'octet codeCount
    
    for (int i = 0; i < codeCount; i++) {
        // Lire le caractère
        if (fread(&codes[i].character, 1, 1, in) != 1) {
            printf("Erreur lecture caractere %d\n", i);
            fclose(in);
            return;
        }
        headerSize++;
        
        // Lire la longueur du code
        unsigned char codeLen;
        if (fread(&codeLen, 1, 1, in) != 1) {
            printf("Erreur lecture longueur code %d\n", i);
            fclose(in);
            return;
        }
        headerSize++;
        
        // Calculer le nombre d'octets nécessaires pour ce code
        int bytesToRead = (codeLen + 7) / 8;  // Arrondi au supérieur
        unsigned char codeBytes[32] = {0};
        
        if (fread(codeBytes, 1, bytesToRead, in) != bytesToRead) {
            printf("Erreur lecture code bytes %d\n", i);
            fclose(in);
            return;
        }
        headerSize += bytesToRead;
        
        // Convertir les octets en chaîne binaire
        codes[i].code[0] = '\0';
        for (int bit = 0; bit < codeLen; bit++) {
            int byteIndex = bit / 8;
            int bitPosition = 7 - (bit % 8);  // Bits stockés MSB first
            
            if ((codeBytes[byteIndex] >> bitPosition) & 1) {
                strcat(codes[i].code, "1");
            } else {
                strcat(codes[i].code, "0");
            }
        }
        
        // Debug: afficher le code lu
        printf("  Code %d: ", i);
        if (codes[i].character >= 32 && codes[i].character <= 126) {
            printf("'%c'", codes[i].character);
        } else if (codes[i].character == 10) {
            printf("\\n");
        } else if (codes[i].character == 13) {
            printf("\\r");
        } else {
            printf("0x%02X", codes[i].character);
        }
        printf(" -> %s\n", codes[i].code);
    }
    
    // 4. Obtenir la taille totale du fichier
    fseek(in, 0, SEEK_END);
    long totalFileSize = ftell(in);
    
    // 5. Lire l'information de padding (dernier octet du fichier)
    fseek(in, -1, SEEK_END);
    unsigned char paddingInfo;
    if (fread(&paddingInfo, 1, 1, in) != 1) {
        printf("Erreur lecture padding\n");
        fclose(in);
        return;
    }
    
    printf("Taille fichier: %ld, Header: %ld, Padding: %d\n", 
           totalFileSize, headerSize, paddingInfo);
    
    // 6. Calculer la fin des données (excluant l'octet de padding)
    long dataEnd = totalFileSize - 1;
    
    // 7. Se repositionner au début des données compressées
    fseek(in, headerSize, SEEK_SET);
    
    // 8. Créer le fichier de sortie
    FILE* out = fopen(outputFile, "wb");
    if (!out) {
        printf("Erreur creation fichier sortie\n");
        fclose(in);
        return;
    }
    
    // 9. DÉCOMPRESSION
    unsigned char byte;              // Octet lu
    char currentCode[256] = {0};     // Code en cours de construction
    int codeIdx = 0;                 // Position dans le code courant
    int totalBytesWritten = 0;       // Compteur de sortie
    
    // Lire jusqu'à la fin des données (excluant padding)
    while (ftell(in) < dataEnd) {
        if (fread(&byte, 1, 1, in) != 1) {
            break;
        }
        
        long currentPos = ftell(in);
        int bitsToProcess;
        
        // Déterminer combien de bits sont valides dans cet octet
        if (currentPos == dataEnd) {
            bitsToProcess = paddingInfo;  // Dernier octet : bits valides
            printf("Dernier octet: bits=%d, valeur=0x%02X\n", bitsToProcess, byte);
        } else {
            bitsToProcess = 8;            // Octet normal : 8 bits
        }
        
        // Traiter chaque bit valide (de gauche à droite)
        for (int i = 7; i >= 8 - bitsToProcess; i--) {
            int bit = (byte >> i) & 1;  // Extraire le bit
            
            // Ajouter le bit au code courant
            currentCode[codeIdx] = bit ? '1' : '0';
            currentCode[codeIdx + 1] = '\0';
            codeIdx++;
            
            // Rechercher si ce code correspond à un caractère
            for (int j = 0; j < codeCount; j++) {
                if (strcmp(currentCode, codes[j].code) == 0) {
                    // Écrire le caractère décodé
                    fwrite(&codes[j].character, 1, 1, out);
                    totalBytesWritten++;
                    
                    // Debug: afficher le caractère écrit
                    if (codes[j].character >= 32 && codes[j].character <= 126) {
                        printf("Ecrit: '%c'\n", codes[j].character);
                    } else if (codes[j].character == 10) {
                        printf("Ecrit: \\n\n");
                    } else if (codes[j].character == 13) {
                        printf("Ecrit: \\r\n");
                    }
                    
                    // Réinitialiser pour le prochain code
                    codeIdx = 0;
                    currentCode[0] = '\0';
                    break;
                }
            }
        }
    }
    
    // 10. Vérifier s'il reste un code incomplet (erreur potentielle)
    if (codeIdx > 0) {
        printf("ATTENTION: Code incomplet reste: %s\n", currentCode);
    }
    
    // 11. Fermer les fichiers
    fclose(in);
    fclose(out);
    
    printf("Octets écrits: %d\n", totalBytesWritten);
    printf("✅ Fichier decompresse : %s\n", outputFile);
}