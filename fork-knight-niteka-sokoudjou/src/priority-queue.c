#include "../headers/priority-queue.h"
#include <stdio.h>
#include <stdlib.h>
#define MATCH_SIZE 12

t_priority_queue * createPriorityQueue() {
    // Allocation mémoire pour la file de priorité
    t_priority_queue *queue = createQueue();

    // Création de la file interne
    queue->head = NULL;
    queue->tail = NULL;

    // Ici, la file de priorité est vide et prête à l'emploi
    return queue;
}

void insertWithPriority(t_priority_queue * queue, Player * player) {
    if (queue == NULL) {
        return;
    }
    t_cell* newCell = createCell(player);//nouvelle cellule
    //cas 1 : liste vide
    if (queue->head == NULL) {
        queue->head = newCell;
        queue->tail = newCell;
        return;
    }
    //cas 2 : insertion en tete
    if (newCell->value->spicyIndex > queue->head->value->spicyIndex) {
        newCell->next = queue->head;
        queue->head = newCell;
        return;
    }

    t_cell* temp = queue->head;
    //cas 3 : insertion au milieu ou à la fin
    while (temp->next != NULL &&
        temp->next->value->spicyIndex >= newCell->value->spicyIndex) {
        temp = temp->next;
    }
    newCell->next = temp->next;
    temp->next = newCell;
    //update tail
    if (newCell->next == NULL) {
        queue->tail = newCell;
    }
}

Player * removeHighestPriority(t_priority_queue * queue) {
    if (queue == NULL) {
        return NULL;
    }
    if (queue->head == NULL) {
        return NULL;
    }
    t_cell* removed_cell = queue->head; //creee un nouveau cellule
    Player * top_player = removed_cell->value; //put the removed player in the newly declared top_player
    queue->head = removed_cell->next; // rearrengé la liste
    //retirer le dernier joueur
    if (queue->head==NULL) {
        queue->tail = NULL;
    }
    //retirer avec success!!
    if (top_player != NULL) {
        top_player->inQueue=0;
    }
    free(removed_cell);
    return top_player;
}

void displayPriorityQueue(t_priority_queue * queue) {
//verifie si la file existe ou est vide
        if (queue == NULL || queue->head == NULL) {
            printf("====== File de Priorité ======\n");
            printf("Aucun joueur.\n");
            printf("==============================\n");
            return;
        }
// debut d'affichage de la file priorite
        printf("====== File de Priorité ======\n");
// pointeur qui parcour la file en commencant par la tete
        t_cell *current = queue->head;
        int index = 1;

        while (current != NULL) {
            Player *p = current->value;

            printf("%d. [%-10s | Lvl: %-2d | Spicy: %d]",
                   index,
                   p->username,
                   p->level,
                   p->spicyIndex);

            if (index == 1) {
                printf(" (max)");
            }

            printf("\n");
//passage a la cellule suivante
            current = current->next;
            index++;
        }

    // affiche de la somme des joueurs
        printf("Total: %d joueurs\n", index - 1);
        printf("==============================\n");
    }



void destroyPriorityQueue(t_priority_queue *queue)
{
    //verifie si la file existe
    if (queue == NULL)
        return;
// parcours de toutes les cellules
    t_cell *current = queue->head;
    //Libération de toutes les cellules de la file
    while (current != NULL) {
        //sauvegarde de la cellule suivante
        t_cell *next = current->next;
        //liberation de la structure cellule priorite
        free(current);
        // passage a la cellule suivante
        current = next;
    }

    free(queue);
}

void formBalancedMatch(t_priority_queue* queue) {
    Player *players[MATCH_SIZE];
    int count = 0;

    if (queue == NULL) {
        return;
    }

    while (count < MATCH_SIZE)
    {
        players[count] = removeHighestPriority(queue);
        if (!players[count])
            break;
        count++;
    }

    if (count < MATCH_SIZE) //tester si la partie est ramplie
    {
        printf("Not enough players to form a match\n");
        return;
    }

    int min = players[0]->spicyIndex;
    int max = players[0]->spicyIndex;

    for (int i = 1; i < MATCH_SIZE; i++) //arrangé les joueurs par spicyIndex
    {
        if (players[i]->spicyIndex < min)
            min = players[i]->spicyIndex;
        if (players[i]->spicyIndex > max)
            max = players[i]->spicyIndex;
    }

    printf("Match participants:\n");
    for (int i = 0; i < MATCH_SIZE; i++) //afficher le spicyIndex des joueurs
    {
        printf("Player %d | spicyIndex: %d\n",
               i + 1,
               players[i]->spicyIndex);
    }

    printf("Level gap: %d\n", max - min);

    printf("Match simulated successfully\n\n");
}

