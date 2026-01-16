===========================================================================================
                              READ ME
===========================================================================================
********************STRUCTURE DU PROGRAM*************************
FORK-KNIGHT/
   |---src/
   |   |---array-utils.c
   |   |---list-utilis.c
   |   |---main.c
   |   |---match.c
   |   |---player.c
   |   |---priority-queue.c
   |   |---simulation.c
   |   |---test-simulation.c
   |---header/
   |   |---array-utils.h
   |   |---list-utilis.h
   |   |---match.h
   |---header/
      |   |---array-utils.h
      |   |---list-utilis.h
      |   |---match.h
      |   |---player.h
      |   |---priority-queue.h
      |   |---simulation.h
      |---tests
      |   |---part1
      |   |   |---test_array.utils.c
      |   |   |---test_player.c
      |   |---part2
      |   |   |---test_dynamic_array.c
      |   |---part3
      |   |   |---test_list_utlis.c
      |    |   |---part4
      |    |   |   |---test_priority_queue.c
      |    |   |---part5
      |    |   |   |---test_match.c

********************************ARCHITECTURE DU PROJET********************************************
patie 1: modelisation des données et structures de base
Programme en C utilisant une structure Player et un tableau statique pour gérer des joueurs fictifs.
Fonctionnalités : affichage, ajout, suppression, recherche par pseudo et tri par indice de piquant.
Code organisé en fichiers .c et .h pour une structure modulaire.
Limites : tableau de taille fixe.

partie2: gestion dynamique des joueurs
-------------------------Fonctions principales-----------------------
Création et destruction d'un tableau dynamique (createPlayerArray, destroyPlayerArray).
Chargement et sauvegarde depuis/vers un fichier texte (loadPlayers, savePlayers).
----------------------------------------------------------------------
Vérification de la cohérence des fonctionnalités précédentes : ajout, suppression, recherche, tri, affichage.
Gestion des erreurs : allocation mémoire et ouverture/lecture/écriture des fichiers.
Fichiers de données stockés dans input/

partie3: matchmaking basique
t_cell : cellule contenant un pointeur vers un Player et le pointeur vers la cellule suivante.
t_queue : file (queue) avec head et tail pour accéder respectivement au premier et au dernier élément.
Chaque joueur rejoint la file en fin et sort en début (FIFO).

-------------------------Fonctions principales-----------------------
Création / destruction de cellule et file (createCell, destroyCell, createQueue, destroyQueue)
Vérification vide (isQueueEmpty)
Ajout / retrait de joueur (enqueue, dequeue)
Affichage (displayQueue)
----------------------------------------------------------------------
Points clés :
Les cellules sont libérées sans toucher aux joueurs.
player->inQueue mis a jour automatiquement.
Gère file vide ou 1 seul élément.

partie4: matchmaking intelligent
File triée selon le spicyIndex des joueurs (décroissant).
Le joueur en tête a le spicyIndex le plus élevé, pour des matchs équilibrés.

-----------------Fonctions principales----------------------
createPriorityQueue() / destroyPriorityQueue() : création et destruction de la file
insertWithPriority(t_priority_queue, Player*)* : insertion triée par spicyIndex
removeHighestPriority(t_priority_queue*) : retrait du joueur en tête (spicyIndex max)
displayPriorityQueue(t_priority_queue*) : affichage en ordre décroissant
---------------------------------------------------------------
Particularités
Les cellules sont libérées sans toucher aux joueurs
player->inQueue mis a jour automatiquement
Gère tous les cas : file vide, insertion en tête, milieu ou fin

partie5: gestion des matchs et parties
Simule des matchs avec jusqu'a 12 joueurs.
Match : players (joueurs), results (indices triés), numPlayers

----------------------------Fonctions---------------------------
Création / destruction : createMatch, destroyMatch
Ajout joueurs : addMatchPlayers (depuis file FIFO ou priorité)
Simulation : simulateMatch (Fisher-Yates)
Mise a  jour stats : updatePlayerStats
Affichage : displayMatchInfo, displayMatchResult
Lancement complet : launchMatch, launchBalancedMatch
------------------------------------------------------------------
Gère erreurs et limit a 12 joueurs

partie6 : similation complete et finalisation

******************************UTILISATION DU PROGRAMME************************************

Pour lancer le programme : ./test-compile.sh
Description du menu principal

Le menu permet de gérer les joueurs, les files d’attente et les matchs :

-----------------------Gestion des joueurs----------------------------
Charger les joueurs depuis un fichier
Sauvegarder les joueurs dans un fichier
Ajouter, retirer et rechercher un joueur
Trier et afficher les joueurs
------------------------------------------------------------------------

-----------------------File d’attente (FIFO)----------------------------
Ajouter un ou plusieurs joueurs à la file
Retirer un joueur
Afficher la file d’attente
Lancer un match depuis la file d’attente
-------------------------------------------------------------------------

-----------------------File de priorité----------------------------------
Ajouter des joueurs avec priorité (selon le spicyIndex)
Afficher la file de priorité
Retirer le joueur avec la priorité la plus élevée
Lancer un match équilibré depuis la file de priorité
--------------------------------------------------------------------------

------------------------Matchmaking---------------------------------------
Former des matchs simples ou équilibrés
Simuler un match
Mettre à jour les statistiques des joueurs
Afficher les résultats des matchs
---------------------------------------------------------------------------
******************************************les bugs****************************************
-CMakeLists n'incluait pas priority-queue.h, list-utils.h et match.h.
-échec du chargement des joueurs a partir d'un fichier.
-fuites de mémoire.
- Priority queue recréée à chaque insertion

