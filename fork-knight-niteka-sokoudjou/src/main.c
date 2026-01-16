#include <stdio.h>
#include <stdlib.h>
#include "../headers/list-utils.h"
#include "../headers/player.h"
#include "../headers/array-utils.h"
#include "../headers/priority-queue.h"
#include "../headers/match.h"


int main() {
    Player** players = NULL;
    t_queue* queue = NULL;
    t_cell* removed = NULL;
    t_priority_queue* priority_queue = NULL;
    int numPlayers = 0;
    int running = 1;

    while (running) {
        printf("\n ===== FORK KNIGHT MATCHMAKER =====\n");
        printf("1. Charger les joueurs depuis un fichier\n"); //ok
        printf("2. Sauvegarder les joueurs dans un fichier\n"); //ok
        printf("3. Ajouter un nouveau joueur\n"); //ok
        printf("4. Retirer un joueur\n"); //ok
        printf("5. Rechercher un joueur\n"); //ok
        printf("6. Trier les joueurs\n"); //ok
        printf("7. Afficher tous les joueurs\n"); //ok
        printf("8. Ajouter un joueur a la file d'attente \n"); //ok
        printf("9. Retirer un joueur de la file d'attente \n"); //ok
        printf("10. Afficher la file d'attente \n"); //ok
        printf("11. Ajouter un joueur a la file de priorite \n"); //ok
        printf("12. Retirer le meilleur joueur (priorite) \n"); //ok
        printf("13. Afficher la file de priorite\n"); //ok
        printf("14. Former un match equilibre (12 meilleurs)\n");
        printf("15. Former un match depuis une file \n");
        printf("16. Former un match depuis une file de priorité \n");
        printf("17. BONUS: Transfert direct vers priority queue \n");
        printf("0. Quitter\n"); //ok

        int choice;
        printf("Choix: ");
        scanf("%d", &choice);

        switch (choice) {

            case 1: {
                char filename[50];
                printf("Nom du fichier: ");
                scanf("%49s", filename);
                char path[100];
                sprintf(path, "../input/%s", filename);
                players = loadPlayers(path, &numPlayers);
                break;
            }

            case 2: {
                char filename[50];
                printf("Nom du fichier: ");
                scanf("%49s", filename);
                char path[100];
                sprintf(path, "../input/%s", filename);
                savePlayers(path, players, numPlayers);
                break;
            }

            case 3: {
                char username[30];
                printf("Nom du joueur à ajouter: ");
                scanf("%29s", username);

                // agrandir la table
                Player **temp = realloc(players, (numPlayers + 1) * sizeof(Player *));
                if (temp == NULL) {
                    printf("Erreur: impossible d'allouer de la mémoire.\n");
                    break;  // test realloc
                }

                players = temp;

                Player *p = createPlayer(username);
                if (p == NULL) {
                    printf("Erreur: impossible de créer le joueur.\n");
                    // tester si joueur et NULL
                    break;
                }

                players[numPlayers] = p;
                numPlayers++;
                break;
            }

            case 4: {
                char username[30];
                char choix;
                printf("Nom du joueur à retirer: ");
                scanf("%29s", username);

                int index = searchPlayerByUsername(players, numPlayers, username);

                if (players == NULL) {
                    break;
                }

                printf("[ UserName: %s | Level: %d | Spicy Index: %d ]\n",
                players[index]->username,
                players[index]->level,
                players[index]->spicyIndex);

                printf("VOULEZ-VOUS SUPPRIMER CE JOUEUR (YES:y / NO:o) : ");
                scanf(" %c", &choix);

                if (choix == 'y') {
                    destroyPlayer(players[index]);
                    for (int i = index; i < numPlayers - 1; i++)
                        players[i] = players[i+1];
                    numPlayers--;
                    break;
                }

                printf("Aucun joueur trouvé.\n");

                break;
            }
            case 5: {
                char username[30];
                printf("Nom du joueur : ");
                scanf("%29s", username);

                if (players == NULL) {
                    break;
                }
                int index = searchPlayerByUsername(players, numPlayers, username);
                printf ( "======================= \n");
                printf ("player:%s  |\n ",players[index] -> username );
                printf ("level:%d   | \n",players[index] -> level);
                printf ("spicyIndex:%d | \n ",players[index] -> spicyIndex);
                printf ("Games:%d   |\n ",players[index] -> numGames);
                printf("Wins:%d   | \n ",players[index] -> numWins);
                printf ("Losses:%d    |\n ",players[index] -> numLosses);
                printf ("inQueue:%d   |\n ",players[index] ->inQueue );
                printf ( "=======================");
                break;
            }
            case 6: {
                sortPlayersBySpicyIndex(players, numPlayers);
                break;
            }
            case 7: {
                displayAllPlayers(players, numPlayers);
                break;
            }
            case 8: {
                //Ajouter un joueur à la file d'attente
                if (players == NULL || numPlayers == 0) {
                    printf("Aucun joueur disponible.\n");
                    break;
                }

                if (queue == NULL) {
                    queue = createQueue(); //cree une file d'attente
                    if (queue == NULL) {
                        printf("Erreur d'allocation de la file.\n");
                        break;
                    }
                }

                int count; //nombre des joueurs ajouter
                printf("Combien de joueurs ajouter : ");
                scanf("%d", &count);

                if (count <= 0 || count > numPlayers) { // count doit etre moin que ou egale au nomber des joueurs
                    printf("Nombre invalide.\n");
                    break;
                }

                for (int i = 0; i < count; i++) {
                    int index;
                    printf("Index du joueur #%d (0 - %d): ", i + 1, numPlayers - 1);
                    scanf("%d", &index);

                    if (index < 0 || index >= numPlayers) {
                        printf("Index invalide.\n");
                    }

                    enqueue(queue, players[index]);
                    players[index]->inQueue = 1;
                }

                printf("%d joueurs ajoutés à la file d’attente.\n", count);
                break;
            }
            case 9: {
                //Retirer un joueur de la file d'attente
                if (queue == NULL || queue->head == NULL) {
                    printf("File vide.\n");
                    break;
                }

                removed = removeHead(queue);
                if (removed == NULL) {
                    printf("ERROR: aucun joueur retirer");
                    break;
                }
                printf("joueur retirer: %s\n",removed->value->username);
                break;
            }
            case 10: {
                //Afficher la file d'attente
                if (queue == NULL) {
                    printf("Aucun joueur disponible.\n");
                    break;
                }
                t_cell *current = queue->head;
                int index = 1;

                while (current != NULL) {
                    Player *p = current->value;

                    printf("%d. [%-30s | Lvl: %-2d | Spicy: %d]",
                           index,
                           p->username,
                           p->level,
                           p->spicyIndex);

                    printf("\n");
                    //passage a la cellule suivante
                    current = current->next;
                    index++;
                }
                break;
            }
            case 11: {
                // Ajouter un joueur à la file de priorité

                if (priority_queue == NULL) {
                    priority_queue = createPriorityQueue();  // cree p-q once
                    if (priority_queue == NULL) {
                        printf("Problème de création de la file de priorité.\n");
                        break;
                    }
                }

                if (removed == NULL) {
                    printf("Aucun joueur a ajouter.\n");
                    break;
                }

                insertWithPriority(priority_queue, removed->value);
                printf("Joueur %s ajouté avec succès.\n",removed->value->username);
                break;
            }
            case 12: {
                //Retirer le meilleur joueur (priorite)
                removeHighestPriority(priority_queue);
                break;
            }
            case 13: {
                // Afficher la file de priorite
                displayPriorityQueue(priority_queue);
                break;
            }
            case 14: {
                //cree un match
                if (priority_queue == NULL) {
                    printf("La file de priorite est vide.\n");
                    break;
                }

                formBalancedMatch(priority_queue);
                break;
            }
            case 15: {
                if (queue == NULL) {
                    printf("La file d’attente est vide ou inexistante.\n");
                    break;
                }

                if (queue->head == NULL) {
                    printf("Pas assez de joueurs dans la file d’attente.\n");
                    break;
                }

                launchMatch(queue);
                printf("Match lance depuis la file d’attente.\n");
                break;
            }

            case 16: {
                if (priority_queue == NULL) {
                    printf("La file de priorite est vide ou inexistante.\n");
                    break;
                }
                launchBalancedMatch(priority_queue);
                printf("Match equilibre lance depuis la file de priorite.\n");
                break;
            }
            case 17: {
                int count;
                printf("Combien de joueurs transferer : ");
                scanf("%d", &count);

                if (priority_queue == NULL) {
                    priority_queue = createPriorityQueue();
                }

                int transferred = 0;

                for (int i = 0; i < count; i++) {
                    t_cell* cell = removeHead(queue);

                    if (cell == NULL) {
                        printf("La file d’attente est vide, arrêt après %d joueurs.\n", transferred);
                        break;
                    }

                    insertWithPriority(priority_queue, cell->value);
                    transferred++;

                    free(cell); // VERY IMPORTANT
                }

                printf("%d joueur(s) transféré(s) vers la file de priorité.\n", transferred);
                break;
            }
            case 0:
                running = 0;
                break;

            default:
                printf("Option invalide.\n");
        }
    }

    destroyPlayerArray(players, numPlayers);
    return 0;
}

