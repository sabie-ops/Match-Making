 #include "../headers/match.h"

Match * createMatch() {
    Match *match = malloc(sizeof(Match)); //allocation dynamic d'un match
    if (match == NULL) {// check si allocation est un success
        printf("Memory allocation failed for match!\n"); //debug
        return NULL;
    }
    match->players = malloc(sizeof(Player) * MATCH_MAX_PLAYERS);  //allocation dynamic des joueur
    if (match->players == NULL) { // check si allocation est un success
        printf("ALLOCATION DES JOUEURS FAILED\n"); //debug
        free(match);
        return NULL;
    }
    // initialisation des valeurs
    match->results = NULL;
    match->numPlayers = 0;

    return match;
}

void destroyMatch(Match * match) {
    if (match== NULL) { //si match est vide free match directement
        free(match);
        return;
    }

    if (match->results != NULL) //else free results then free match
        free(match->results);

    free(match);

}

void simulateMatch(Match * match) {


    int i, j, tmp;

    if (match == NULL || match->numPlayers <= 0) {
        printf("MATCH VIDE!!!\n"); //debug
        return;
    }

    //Libérer results s’il existait déjà (sécurité)
    if (match->results != NULL) {
        free(match->results);
    }


    /* Allocation dynamique du tableau results */
    match->results = malloc(sizeof(int) * match->numPlayers);
    if (match->results == NULL) { //tester si allocation est un success
        printf("ALLOCATION DES RESULTATS FAILED\n"); //debug
        return;
    }

        // Initialisation : 0, 1, 2, ..., numPlayers - 1
    for (i = 0; i < match->numPlayers; i++)
        match->results[i] = i;

    //Algorithme de Fisher-Yates
    for (i = match->numPlayers - 1; i > 0; i--) {
            j = rand() % (i + 1);
            tmp = match->results[i];
            match->results[i] = match->results[j];
            match->results[j] = tmp;
    }
}




void displayMatchResult(const Match * match) {
    if (match== NULL || match->results == NULL) {
        printf("MATCH VIDE!!!\n");
        return;
    }
    printf("========================================\n");
    printf("           MATCH RESULTS\n");
    printf("========================================\n");

    for (int i = 0; i < match->numPlayers; i++) {
        int playerindex = match->results[i];
        int points = 0;

        switch (i) {
            case 0: points = 100; break;
            case 1: points = 75;  break;
            case 2: points = 50;  break;
            case 3: points = 25;  break;
            case 4: points = 0;  break;
            default: printf("choix n'exist pas");  break;
        }
        printf("%d. ", i + 1);

        displayPlayerMini(match->players[playerindex]);
        printf("  (+%d)\n", points);
    }
    printf("========================================\n");
}

void addMatchPlayers(t_queue * queue, Match * match) {
    if (queue == NULL || match == NULL) {
        printf("QUEUE/MATCH VIDE!!!\n");
        return;
    }
    while (match->numPlayers < MATCH_MAX_PLAYERS) {
        Player *player = dequeue(queue);

        if (player == NULL) {
            break; // queue est vide
        }
        match->players[match->numPlayers] = player;
        match->numPlayers++;

        player->inQueue = 0;
    }

}

void displayMatchInfo(const Match * match) {
    if (match == NULL || match->numPlayers <= 0) {
        printf("MATCH VIDE!!!\n");
        return;
    }
    printf("========================================\n");
    printf("           MATCH INFORMATION\n");
    printf("========================================\n");

    printf("Participants: %d\n", match->numPlayers);
    printf("----------------------------------------\n");
    for (int i = 0; i < match->numPlayers; i++) {
        printf("%d", i+1);
        displayPlayerMini(match->players[i]);
        printf("\n");
    }
    printf("========================================\n");
}

void updatePlayerStats(Match * match) {
    if (match == NULL || match->results == NULL) {
        printf("MATCH VIDE!!!\n");
        return;
    }
    int n = match->numPlayers;
    if (n<=1) {
        return;
    }
    int baseGain = 100 / (n - 1);
    for (int r = 0; r < n; r++) {
        int playerIndex = match->results[r];
        Player *p = match->players[playerIndex];
        if (p == NULL) {
            continue;
        }

        /* Update game count */
        p->numGames++;

        /* Update wins / losses */
        if (r == 0) {
            p->numWins++;
        } else {
            p->numLosses++;
        }
        /* Update spicy index */
        int gain = (n - r - 1) * baseGain;
        p->spicyIndex += gain;
    }
}

void launchMatch(t_queue * queue) {
    if (queue == NULL) {
        printf( "Error: queue is NULL.\n");
        return;
    }

    Match *match = createMatch(); //cree le match
    if (match == NULL) {
        printf( "Error: failed to allocate match.\n");
        return;
    }

    addMatchPlayers(queue, match); //addition des joueurs

    if (match->numPlayers == 0) {
        printf( "Error: no players available for the match.\n");
        destroyMatch(match);
        return;
    }
    displayMatchInfo(match); //display les information des joueurs

    simulateMatch(match);
    if (match->results == NULL) {
        printf("Error: failed to simulate match.\n");
        destroyMatch(match);
        return;
    }

    updatePlayerStats(match); //mettre à jour les joueurs
    displayMatchResult(match);//affichage des resultats
    destroyMatch(match);
}

void launchBalancedMatch(t_priority_queue * p_queue) {
    if (p_queue == NULL) {
        return;
    }
    //cree un match
    Match *match = createMatch();
    if (match == NULL) {
        printf( "Error: failed to allocate match.\n");
        return;
    }
    //ajouter les joueurs dans le match
    while (match->numPlayers < MATCH_MAX_PLAYERS &&
           !isQueueEmpty(p_queue)) {
        Player *p = removeHighestPriority(p_queue);
        if (p == NULL) {
            printf( "Error: failed to remove highest priority player.\n");
            destroyMatch(match);
            return;
        }
        match->players[match->numPlayers] = p;
        match->numPlayers++;
    }
    if (match->numPlayers < 2) {
        printf( "Error: no players available for the balanced match.\n");
        destroyMatch(match);
        return;
    }

    simulateMatch(match);
    if (match->results == NULL) {
        printf("Error: failed to simulate match.\n");
        destroyMatch(match);
        return;
    }
    updatePlayerStats(match);
    destroyMatch(match);

}
