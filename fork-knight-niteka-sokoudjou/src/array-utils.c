#include "../headers/array-utils.h"
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#define MAX_PLAYER 100
#define INITIAL_CAPACITY 10
#define USERNAME_MAX 30

int addPlayer(Player* players[], int* count, Player* player) {
    if (*count >= MAX_PLAYER) { //vérifier s'il reste de l'espace dans le tableau
        printf("Trop de joueurs\n");
        return 0;
    }
    players[*count] = player; //ajouter un joueur au tableau
    (*count)++; // incrémenter le compteur de 1
    return 1;
}

int searchPlayerByUsername(Player* players[], int count, const char* username) {
    for (int i = 0; i < count; i++) { //boucle pour parcourir la table des joueurs
        if (strcmp(players[i]->username, username) == 0) {
            return i;
        }
    }
    return -1;
}

int removePlayer(Player* players[], int* count, const char* username) {
    if (players == NULL || count == NULL || username == NULL || *count <= 0) {
        return 0;
    }
    int index = -1;
    //trouver le joueur à supprimer
    for (int i = 0; i < *count; i++) {
        if ( players[i] != NULL && strcmp(players[i]->username, username) == 0) {
            index = i;
            break;
        }
    }
    if (index == -1) { //s'il n'est pas trouvé ou n'existe pas
        return 0;
    }
    destroyPlayer(players[index]); //supprimer ce joueur

    for (int i = index; i < *count - 1; i++) {
        players[i] = players[i + 1]; //Déplacez les éléments restants pour combler l'espace.
    }
    players[*count - 1] = NULL; //anuller dernier case
    //réduire le compteur
    (*count)--;
    return 1; //succès
}

int comparePlayer(const Player* p1, const Player* p2) {
    /*
     *si le rendement est négatif, p1 est plus petit
     *si le rendement est positif, p1 est plus grand
     *Si le rendement est de 0, alors p1 et p2 sont égaux.
     */
    return p1->spicyIndex - p2->spicyIndex;
}

void sortPlayersBySpicyIndex(Player* players[], int count)
{
    if (players == NULL || count < 2) {
        return;
    }

    for (int i = 0; i < count - 1; i++) {
        for (int j = i + 1; j < count; j++) {

            if (players[i] == NULL || players[j] == NULL) {
                continue;
            }
            /* trier en desc */
            if (players[i]->spicyIndex < players[j]->spicyIndex) {
                Player* temp = players[i];
                players[i] = players[j];
                players[j] = temp;
            }
        }
    }
    printf("======= LISTE DES JOUEUR TRIER =======\n");
    for (int i = 0; i < count; i++) {
        printf("[ UserName: %s | Level: %d | Spicy Index: %d ]\n",
         players[i]->username,
         players[i]->level,
         players[i]->spicyIndex);
    }
}

void displayAllPlayers(Player* players[], int count) {
    if (count == 0) {
        printf("tableau vide!.");
        return;
    }
    printf("======= LISTE DES JOUEUR =======\n");
    for (int i = 0; i < count; i++) {
        printf("[ UserName: %s | Level: %d | Spicy Index: %d ]\n",
         players[i]->username,
         players[i]->level,
         players[i]->spicyIndex);
    }
}

// ============================================================================
// Part 2: Dynamic array management
// ============================================================================

Player** createPlayerArray(int size) {
    if (size <= 0) {
        return NULL;
    }
    Player** array =malloc(size * sizeof(Player*));//allocation d'espace memoire
    if (array == NULL) {
        return NULL;
    }
        for (int i = 0; i < size; i++)
            array[i] = NULL;
    return array;
}

void destroyPlayerArray(Player** array, int size) {
    if (array==NULL) {
        return;
    }
    for (int i = 0; i < size; i++) { //free chaque joueur case par case
        if (array[i] != NULL) {
            destroyPlayer(array[i]);  // important if this exists
            array[i] = NULL;
        }
    }
    free(array); //efface tout le tableau
}

// ============================================================================
// Part 2: File I/O
// ============================================================================

Player** loadPlayers(const char* filename, int* numPlayers)
{
    if (filename == NULL || numPlayers == NULL) {
        return NULL;
    }

    FILE* file = fopen(filename, "r"); // ouvir le fichier
    if (file == NULL) {
        printf("File Not Found\n");
        *numPlayers = 0;
        return NULL;
    }

    int count = 0;
    if (fscanf(file, "%d", &count) != 1 || count <= 0) { //lire le fichier
        fclose(file);
        *numPlayers = 0;
        return NULL;
    }

    Player** players = malloc(sizeof(Player*) * count);
    if (players == NULL) {
        fclose(file);
        *numPlayers = 0;
        return NULL;
    }

    for (int i = 0; i < count; i++) {
        char username[USERNAME_MAX];
        int level, spicyIndex, numGames, numWins;
        int numLosses, inQueue;

        if (fscanf(
                file,
                "%s %d %d %d %d %d %d",
                username,
                &level,
                &spicyIndex,
                &numGames,
                &numWins,
                &numLosses,
                &inQueue
            ) != 7) {

            /* Clean up on partial failure */
            for (int j = 0; j < i; j++) {
                destroyPlayer(players[j]);
            }
            free(players);
            fclose(file);
            *numPlayers = 0;
            return NULL;
            }

        Player* p = createPlayer(username);
        if (p == NULL) {
            fclose(file);
            *numPlayers = 0;
            return NULL;
        }

        p->level = level;
        p->spicyIndex = spicyIndex;
        p->numGames = numGames;
        p->numWins = numWins;
        p->numLosses = numLosses;
        p->inQueue = inQueue;

        players[i] = p;
    }

    fclose(file);
    *numPlayers = count;
    return players;
}

void savePlayers(const char* filename, Player** array, int size) {
    if (filename == NULL || array == NULL || size < 0) {
        return;
    }
    FILE* file = fopen(filename, "w"); // ouvrir le fichier en mode ecrire
    if (file == NULL) { //tester si le fichier est ouvert
        printf ("impossible d'ouvrir le fichier %s\n",filename);
        return;
    }
    fprintf(file, "%d\n", size);
    for (int i = 0; i < size; i++) { // parcourir l'array et l'ecrir dans le fichier
        if (array[i] != NULL) {
            fprintf(
                file,
                "%s %d %d %d %d %d %d\n",
                array[i]->username,
                array[i]->level,
                array[i]->spicyIndex,
                array[i]->numGames,
                array[i]->numWins,
                array[i]->numLosses,
                array[i]->inQueue
            );
        }
    }
    fclose (file);//fermeture du fichier
}
