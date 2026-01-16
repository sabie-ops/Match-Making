#include "../headers/player.h"
#include <string.h>
#define USERNAME_MAX 30
Player* createPlayer(const char* username) {
    if (username == NULL) {
        return NULL;
    }
    Player* player = malloc(sizeof(Player));
    if (player == NULL) {
        return NULL;
    }

    /* Initializer le struct a 0 */
    memset(player, 0, sizeof(Player));

    /* Copier username dans le array */
    strncpy(player->username, username, USERNAME_MAX - 1);
    player->username[USERNAME_MAX - 1] = '\0'; //dernier caractere doit etre \0
    player-> level = 1;
    player-> spicyIndex = 1000;
    player-> numGames = 0;
    player-> numWins = 0;
    player-> numLosses = 0;
    player-> inQueue = 0;
    return player;
}

void destroyPlayer(Player* player) {
    if (player == NULL) return;

    free(player); //free l'espace memoire du joueur
}

void displayPlayer(const Player* player) {
    if (player== NULL) { //vérifier si player est vide
        return;
    }
    //affichage du joueur
    printf ( "=======================");
    printf ("player:%s \n ",player -> username );
    printf ("level:%d   | ",player -> level);
    printf ("spicyIndex:%d \n ",player -> spicyIndex);
    printf ("Games:%d   | ",player -> numGames);
    printf("Wins:%d   | ",player -> numWins);
    printf ("Losses:%d  \n ",player -> numLosses);
    printf ("inQueue:%d \n ",player ->inQueue );
    printf ( "=======================");
}



void displayPlayerMini(const Player* player) {
    if (player== NULL) {//vérifier si player est vide
        return;
    }
    //affichage du joueur
    printf("player: %s | Level: %d | Spicy Index: %d\n", player->username, player->level, player->spicyIndex);
}

