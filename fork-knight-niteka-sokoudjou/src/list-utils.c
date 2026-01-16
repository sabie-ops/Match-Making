#include "../headers/list-utils.h"

t_cell * createCell(Player * player) {
        // Allouer de la mémoire pour une nouvelle cellule
        t_cell * new_cell = (t_cell *) malloc(sizeof(t_cell));

        if (new_cell == NULL) {
            printf("Erreur d'allocation mémoire\n");
            exit(1);
        }

        // Initialiser la cellule
        new_cell->value = player;
        new_cell->next = NULL;

        return new_cell;
}

void destroyCell(t_cell * cell) {
    if (cell == NULL) {
        return;
    }
    free(cell);
}

t_queue * createQueue() {
    t_queue* queue = (t_queue *) malloc(sizeof(t_queue));
    queue->head = NULL;
    queue->tail = NULL;
    return queue;

}   

int isQueueEmpty(t_queue * queue) {

    if (queue == NULL) {
        return 1;
    }

    return queue->head == 0;
}
void displayQueue(t_queue * queue) {
    t_cell * cur = queue->head; // Initialiser le pointeur à la tête
    printf("Liste : ");
    while (cur != NULL) {// Tant que cur pointe sur une cellule
        printf("%p \n ", cur->value);// Traiter la cellule courante
        cur = cur->next; // Avancer le pointeur
    }
    printf("NULL\n");
}
void enqueue(t_queue * queue, Player * player) {
    if (queue == NULL || player == NULL) {
        return;
    }
    player->inQueue = 1;
    t_cell * new_cell = createCell(player);
    // Cas 1 : Liste vide
    if (queue->head == NULL) {
        queue->head = new_cell;
        queue->tail = new_cell;
        return;
    }

    queue->tail->next = new_cell;
    queue->tail = new_cell;
}

Player * dequeue(t_queue * queue) {
    //verifie si le head ne pas vide
    if (queue->head == NULL) {
        return NULL;
    }
    t_cell * dequeued_cell = queue->head; //variable tmp
    Player * player = dequeued_cell->value;
    queue->head = dequeued_cell->next; //avance l'entete
    if (queue->head == NULL) {
        queue->tail = NULL;
    }
    //mise a jour des joueurs
    if (player != NULL) {
        player->inQueue=0;
    }
    free(dequeued_cell);
    return player;
}

t_cell * removeHead(t_queue * queue) {
    if (queue == NULL || queue->head == NULL)
        return NULL;

    // Cell a enleve
    t_cell *removed = queue->head;

    // metre a jour le head
    queue->head = removed->next;

    // si queue est vide, changer tail
    if (queue->head == NULL)
        queue->tail = NULL;

    // Mark player as no longer in queue
    if (removed->value != NULL)
        removed->value->inQueue = 0;

    // Deconnecte removed cell
    removed->next = NULL;

    return removed;
}

void destroyQueue(t_queue* queue) {
    if (queue == NULL)
        return; // si queue est vide supprimer
    while (queue->head != NULL) {
        t_cell *cell = removeHead(queue); //vider le head
        destroyCell(cell);//destoy la cellule enleve
    }
    free(queue);//supprimer la file
}